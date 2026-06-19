#include "DatabaseManager.h"
#include <QDebug>
#include <QDir>
#include <QStandardPaths>

namespace aicut::core {

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager instance;
    return instance;
}

DatabaseManager::~DatabaseManager() {
    close();
}

bool DatabaseManager::initialize(const QString& dbPath) {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (m_initialized) {
        qWarning() << "DatabaseManager is already initialized.";
        return true;
    }

    if (QSqlDatabase::contains("aicut_db")) {
        m_db = QSqlDatabase::database("aicut_db");
    } else {
        m_db = QSqlDatabase::addDatabase("QSQLITE", "aicut_db");
    }

    m_db.setDatabaseName(dbPath);

    if (!m_db.open()) {
        qCritical() << "Failed to open database:" << m_db.lastError().text();
        return false;
    }

    if (!createSchema()) {
        qCritical() << "Failed to create database schema.";
        m_db.close();
        return false;
    }

    m_initialized = true;
    qInfo() << "Database initialized successfully at" << dbPath;
    return true;
}

bool DatabaseManager::isInitialized() const {
    return m_initialized;
}

void DatabaseManager::close() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_initialized && m_db.isOpen()) {
        m_db.close();
    }
    m_initialized = false;
}

bool DatabaseManager::createSchema() {
    QStringList queries = {
        "CREATE TABLE IF NOT EXISTS projects ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "name TEXT NOT NULL, "
        "created_at DATETIME DEFAULT CURRENT_TIMESTAMP, "
        "updated_at DATETIME DEFAULT CURRENT_TIMESTAMP, "
        "resolution_w INTEGER DEFAULT 1920, "
        "resolution_h INTEGER DEFAULT 1080, "
        "framerate REAL DEFAULT 30.0, "
        "color_space TEXT DEFAULT 'sRGB'"
        ")",
        
        "CREATE TABLE IF NOT EXISTS assets ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "project_id INTEGER, "
        "type TEXT, "
        "file_path TEXT, "
        "proxy_path TEXT, "
        "duration_ms INTEGER, "
        "width INTEGER, "
        "height INTEGER, "
        "has_proxy BOOLEAN DEFAULT 0, "
        "FOREIGN KEY(project_id) REFERENCES projects(id)"
        ")",

        "CREATE TABLE IF NOT EXISTS tracks ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "project_id INTEGER, "
        "type TEXT, "
        "z_index INTEGER, "
        "is_locked BOOLEAN DEFAULT 0, "
        "is_muted BOOLEAN DEFAULT 0, "
        "is_hidden BOOLEAN DEFAULT 0, "
        "FOREIGN KEY(project_id) REFERENCES projects(id)"
        ")",

        "CREATE TABLE IF NOT EXISTS clips ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "track_id INTEGER, "
        "asset_id INTEGER, "
        "start_time_ms INTEGER, "
        "duration_ms INTEGER, "
        "trim_in_ms INTEGER, "
        "speed REAL DEFAULT 1.0, "
        "FOREIGN KEY(track_id) REFERENCES tracks(id), "
        "FOREIGN KEY(asset_id) REFERENCES assets(id)"
        ")",

        "CREATE TABLE IF NOT EXISTS properties ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "clip_id INTEGER, "
        "property_key TEXT, "
        "property_value TEXT, "
        "FOREIGN KEY(clip_id) REFERENCES clips(id)"
        ")",

        "CREATE TABLE IF NOT EXISTS history_stack ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "project_id INTEGER, "
        "action_type TEXT, "
        "serialized_state BLOB, "
        "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP, "
        "FOREIGN KEY(project_id) REFERENCES projects(id)"
        ")"
    };

    for (const QString& qStr : queries) {
        QSqlQuery query(m_db);
        if (!query.exec(qStr)) {
            qCritical() << "Schema creation failed for query:" << qStr << "\nError:" << query.lastError().text();
            return false;
        }
    }

    return true;
}

} // namespace aicut::core
