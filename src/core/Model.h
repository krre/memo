#pragma once
#include "Id.h"
#include <QString>
#include <QDate>
#include <QJsonArray>

struct Meta {
    enum class Field {
        Version,
        SelectedId
    };

    static QString fieldName(Field field) {
        switch (field) {
            case Field::Version: return "version";
            case Field::SelectedId: return "selected_id";
        }

        Q_UNREACHABLE();
        return {};
    }
};

struct Note {
    enum class Field {
        ParentId,
        Line,
        Pos,
        Depth,
        Title,
        Note,
        Markdown
    };

    Id id;
    Id parentId;
    int pos;
    int depth;
    QString title;
    QString note;
    QString createdAt;
    QString updatedAt;
    bool markdown;

    static QString fieldName(Field field) {
        switch (field) {
            case Field::ParentId: return "parent_id";
            case Field::Line: return "line";
            case Field::Pos: return "pos";
            case Field::Depth: return "depth";
            case Field::Title: return "title";
            case Field::Note: return "note";
            case Field::Markdown: return "markdown";
        }

        Q_UNREACHABLE();
        return {};
    }
};

using Notes = QList<Note>;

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

using Birthdays = QList<Birthday>;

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

using Reminders = QList<Reminder>;

struct TaskGroup {
    Id id;
    QString name;
};

using TaskGroups = QList<TaskGroup>;

struct TaskInitiator {
    Id id;
    Id groupId;
    QString group;
    QString name;
};

using TaskInitiators = QList<TaskInitiator>;

struct Task {
    static constexpr auto DateFormat = "dd.MM.yyyy";

    Id id;
    Id groupId;
    Id initiatorId;
    QDate date;
    QString group;
    QString initiator;
    QString name;
    QString description;
    bool completed;
};

using Tasks = QList<Task>;
