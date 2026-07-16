#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <pqxx/pqxx>

class Database
{
public:
    Database();

    pqxx::connection& getConnection();

private:
    static std::string getConnectionString();

    pqxx::connection connection_;
};

#endif