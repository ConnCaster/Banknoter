#include "core/database/db_manager.h"

namespace database {

    DatabaseManager::DatabaseManager(const std::string& path)
        : m_database(path, SQLite::OPEN_READWRITE)
    {}

}