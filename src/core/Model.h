#pragma once
#include "Id.h"
#include <QString>
#include <QDate>
#include <QJsonArray>

struct Note {
    Id id;
    Id parentId;
    int pos;
    int depth;
    QString title;
    QString note;
    QString createdAt;
    QString updatedAt;
    bool markdown;
};

struct FindNote {
    Id id;
    QString title;
};

struct Birthday {
    static constexpr auto DateFormat = "dd.MM.yyyy";

    Id id;
    QDate date;
    QString name;
};

struct Reminder {
    enum class Mode {
        Once,
        Repeat
    };

    using Days = QList<int>;
    static constexpr auto TermFormat = "dd.MM.yyyy";

    Id id;
    QString name;
    QString description;
    Mode mode;
    QDate term;
    Days daysOfMonth;
    Days daysOfWeek;
    bool enabled;

    static QString modeToString(Mode mode) {
        switch (mode) {
            case Mode::Once:   return QObject::tr("Once");
            case Mode::Repeat: return QObject::tr("Repeat");
        }

        return {};
    }

    static QString daysToJson(const Days& days) {
        QJsonArray result;

        for (const int day : days) {
            result.append(day);
        }

        return QJsonDocument(result).toJson(QJsonDocument::Compact);
    }

    static Days jsonToDays(const QString& json) {
        Days result;
        const QJsonArray days = QJsonDocument::fromJson(json.toUtf8()).array();

        for (const auto& day : days) {
            result.append(day.toInt());
        }

        return result;
    }
};
