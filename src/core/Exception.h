#pragma once
#include <QString>

class Exception : public std::exception {
public:
    explicit Exception(const QString& message) : m_message(message) , m_utf8(message.toUtf8()) {}

    QString error() const { return m_message; }

    const char* what() const noexcept override {
        return m_utf8.constData();
    }

private:
    QString m_message;
    QByteArray m_utf8;
};
