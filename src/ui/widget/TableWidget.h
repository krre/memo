#pragma once
#include <QTableWidget>

class TableWidget : public QTableWidget {
public:
    TableWidget(const QStringList& columns);
};
