#include "NameHandler.h"
#include "database/Database.h"
#include <QHttpServerResponse>
#include <QJsonObject>

NameHandler::NameHandler(Database* database) : Handler(database) {

}

QHttpServerResponse NameHandler::buildResponse() {
    QJsonObject params;
    params["name"] = database()->name();

    return QHttpServerResponse(params);
}
