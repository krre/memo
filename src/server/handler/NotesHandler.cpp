#include "NotesHandler.h"
#include "database/Database.h"
#include <QHttpServerResponse>
#include <QJsonObject>
#include <QJsonArray>

NotesHandler::NotesHandler(Database* database) : Handler(database) {

}

QHttpServerResponse NotesHandler::buildResponse() {
    QJsonArray result;

    for (const Note& note : database()->notes()) {
        QJsonObject params;
        params["id"] = note.id.toJson();
        params["parentId"] = note.parentId.toJson();
        params["pos"] = note.pos;
        params["depth"] = note.depth;
        params["title"] = note.title;
        params["note"] = note.note;

        result.append(params);
    }

    return QHttpServerResponse(result);
}
