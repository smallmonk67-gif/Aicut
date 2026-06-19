#pragma once

#include <QString>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <memory>
#include <mutex>

namespace aicut::core {

class DatabaseManager {
public:
    static DatabaseManager& instance();

    bool initialize(const QString& dbPath);
    bool isInitialized() const;
    void close();

    // Prevent copy and move
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;
    DatabaseManager(DatabaseManager&&) = delete;
    DatabaseManager& operator=(DatabaseManager&&) = delete;

private:
    DatabaseManager() = default;
    ~DatabaseManager();

    bool createSchema();

    QSqlDatabase m_db;
    bool m_initialized = false;
    std::mutex m_mutex;
};

} // namespace aicut::core
