#include "TableWidget.h"
#include <QHeaderView>

TableWidget::TableWidget(const QStringList& columns) : QTableWidget(0, columns.count()) {
    setHorizontalHeaderLabels(columns);
    setSelectionBehavior(QAbstractItemView::SelectRows);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    horizontalHeader()->setHighlightSections(false);
    verticalHeader()->setVisible(false);

    connect(selectionModel(), &QItemSelectionModel::selectionChanged, this, [this] {
        if (selectionBehavior() == QAbstractItemView::SelectRows && selectionModel()->selectedRows().isEmpty()) {
            setCurrentItem(nullptr);
        }
    });
}
