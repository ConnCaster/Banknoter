#ifndef BANKNOTER_DB_MANAGER_H
#define BANKNOTER_DB_MANAGER_H

#include <cstdint>
#include <string>
#include <vector>

#include <SQLiteCpp/SQLiteCpp.h>

namespace database {

constexpr std::string_view db_path = "/home/user/dir/programming/C++/Banknoter/db/Banknotes.db";

struct Banknote {
    std::string name;
    uint32_t nominal;
    std::string country;
    uint16_t year;
    uint16_t amount;
    std::string condition;
    std::string material;
    std::string description;
    uint32_t purchase_prise;
};

class DatabaseManager {
public:
    DatabaseManager(const std::string& path);
    ~DatabaseManager() = default;

    template <typename RawFields = Banknote>
    std::vector<RawFields> GetAllRows() const {
        SQLite::Statement query(
            m_database,
            R"(
            SELECT
                b.name,
                b.nominal,
                b.country,
                b.year,
                b.amount,
                c.condition,
                m.material,
                b.description,
                b.purchase_price
            FROM banknotes b
            LEFT JOIN conditions c ON c.id = b.condition
            LEFT JOIN materials  m ON m.id = b.material
            )"
        );

        std::vector<RawFields> result;
        while (query.executeStep()) {
            result.emplace_back(RawFields{
                query.getColumn(0).getString(),
                query.getColumn(1).getUInt(),
                query.getColumn(2).getString(),
                query.getColumn(3).getUInt(),
                query.getColumn(4).getUInt(),
                query.getColumn(5).getString(),
                query.getColumn(6).getString(),
                query.getColumn(7).getString(),
                query.getColumn(8).getUInt(),
            });
        }
        return result;
    }

private:
    SQLite::Database m_database;
};

}

#endif //BANKNOTER_DB_MANAGER_H
