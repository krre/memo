#pragma once
#include "core/Exception.h"

class QSqlError;
class QSqlQuery;

class DatabaseError : public Exception {
public:
    DatabaseError(const QSqlError& error);
};

class SqlQueryError : public Exception {
public:
    SqlQueryError(const QSqlQuery& query);
};
