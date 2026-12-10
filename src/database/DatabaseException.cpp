#include "DatabaseException.h"
#include <QSqlError>
#include <QSqlQuery>

DatabaseError::DatabaseError(const QSqlError& error)
    : Exception(QString("Database error: %1. %2").arg(error.databaseText(), error.driverText())) {
}

SqlQueryError::SqlQueryError(const QSqlQuery& query)
    : Exception(QString("SQL query error: %1. %2. %3").arg(query.lastError().databaseText(), query.lastError().driverText(), query.lastQuery())) {
}
