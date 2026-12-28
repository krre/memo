#include "HttpServerManager.h"
#include "database/Database.h"
#include "core/SafeString.h"
#include "core/Exception.h"
#include "settings/Settings.h"
#include "handler/NameHandler.h"
#include "handler/NotesHandler.h"
#include <QHttpServer>
#include <QSslServer>
#include <QFile>
#include <QSslKey>

HttpServerManager::HttpServerManager(Database* database, QObject* parent)
    : QObject(parent), m_database(database) {
}

void HttpServerManager::start(quint16 port, const SafeString& token, const SafeString& certificatePath, const SafeString& privateKeyPath) {
    stop();

    QFile certFile(certificatePath);

    if (!certFile.open(QIODevice::ReadOnly)) {
        throw Exception(QString("Failed to open certificate: %1").arg(certificatePath));
    }

    QSslCertificate certificate(&certFile, QSsl::Pem);
    certFile.close();

    QFile keyFile(privateKeyPath);

    if (!keyFile.open(QIODevice::ReadOnly)) {
        throw Exception(QString("Failed to open private key: %1").arg(privateKeyPath));
    }

    QSslKey privateKey(&keyFile, QSsl::Rsa, QSsl::Pem);
    keyFile.close();

    m_httpServer = new QHttpServer(this);
    m_tcpServer = new QSslServer(this);

    QSslConfiguration sslConfiguration;
    sslConfiguration.setLocalCertificate(certificate);
    sslConfiguration.setPrivateKey(privateKey);

    static_cast<QSslServer>(m_tcpServer).setSslConfiguration(sslConfiguration);

    startImpl(port, token);
}

void HttpServerManager::start(quint16 port, const SafeString& token) {
    stop();

    m_tcpServer = new QTcpServer(this);
    m_httpServer = new QHttpServer(this);

    startImpl(port, token);
}

void HttpServerManager::stop() {
    if (!m_httpServer) return;

    delete m_tcpServer;
    m_tcpServer = nullptr;

    delete m_httpServer;
    m_httpServer = nullptr;

    qInfo().noquote() << "Server stopped";
}

void HttpServerManager::applySettings(Settings* settings) {
    stop();

    if (!settings->serverEnabled()) {
        return;
    }

    QString token = settings->serverToken();

    if (token.isEmpty()) {
        throw Exception("Server token is empty");
    }

    int port = settings->serverPort();

    if (settings->serverSslEnabled()) {
        QString certificate = settings->serverCertificate();

        if (certificate.isEmpty()) {
            throw Exception("Server SSL certificate path is empty");
        }

        QString privateKey = settings->serverPrivateKey();

        if (privateKey.isEmpty()) {
            throw Exception("Server SSL private key is empty");
        }

        start(port, SafeString(token), SafeString(certificate), SafeString(privateKey));
    } else {
        start(port, SafeString(token));
    }
}

void HttpServerManager::startImpl(quint16 port, const SafeString& token) {
    if (!port) {
        throw Exception("Server port is zero");
    }

    m_httpServer->route("/name", [=, this] (const QHttpServerRequest& request, QHttpServerResponder& responder) {
        responder.sendResponse(NameHandler(m_database).exec(request, token));
    });

    m_httpServer->route("/notes", [=, this] (const QHttpServerRequest& request, QHttpServerResponder& responder) {
        responder.sendResponse(NotesHandler(m_database).exec(request, token));
    });

    if (!m_tcpServer->listen(QHostAddress::Any, port) || !m_httpServer->bind(m_tcpServer)) {
        stop();
        throw Exception(QString("Failed to start server on port: %1").arg(port));
    } else {
       qInfo().noquote() << "Server started on port" << port;
    }
}
