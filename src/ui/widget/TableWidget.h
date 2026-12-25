#pragma once
#include "core/Id.h"
#include <QTableWidget>

class IdTableWidgetItem : public QTableWidgetItem {
public:
    explicit IdTableWidgetItem(Id id) {
        setText(id.toString());
        setData(Qt::UserRole, id.value());
    }

    bool operator<(const QTableWidgetItem& other) const override {
        return data(Qt::UserRole).toInt() < other.data(Qt::UserRole).toInt();
    }
};

class BoolTableWidgetItem : public QTableWidgetItem {
public:
    explicit BoolTableWidgetItem(bool on) {
        setText(on ? QObject::tr("Yes") : QObject::tr("No"));
        setData(Qt::UserRole, on);
    }

    bool operator<(const QTableWidgetItem& other) const override {
        return data(Qt::UserRole).toBool() < other.data(Qt::UserRole).toBool();
    }
};

class DateTableWidgetItem : public QTableWidgetItem {
public:
    explicit DateTableWidgetItem(const QDate& date, const QString& format = "dd.MM.yyyy") {
        if (date.isValid()) {
            setText(date.toString(format));
            setData(Qt::UserRole, date);
        }
    }

    bool operator<(const QTableWidgetItem& other) const override {
        return data(Qt::UserRole).toDate() < other.data(Qt::UserRole).toDate();
    }
};

class ReadOnlyTableWidgetItem : public QTableWidgetItem {
public:
    ReadOnlyTableWidgetItem(const QString& text) : QTableWidgetItem(text) {
        setFlags(flags() ^ Qt::ItemIsEditable);
    }
};

class TableWidget : public QTableWidget {
public:
    TableWidget(const QStringList& columns);
};
