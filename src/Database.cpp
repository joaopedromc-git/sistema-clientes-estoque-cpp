#include "Database.h"

#include <cstdlib>
#include <stdexcept>

Database::Database()
    : connection_{getConnectionString()}
{
    if (!connection_.is_open())
    {
        throw std::runtime_error(
            "Nao foi possivel abrir a conexao com o banco."
        );
    }
}

pqxx::connection& Database::getConnection()
{
    return connection_;
}

std::string Database::getConnectionString()
{
    const char* databaseUrl = std::getenv("DATABASE_URL");

    if (databaseUrl == nullptr)
    {
        throw std::runtime_error(
            "Variavel DATABASE_URL nao configurada."
        );
    }

    return databaseUrl;
}