#include <iostream>
#include <string>

/**
 * SQLite 本地缓存模块
 * 实际应使用 sqlite3 C API
 *
 * 表结构:
 *   CREATE TABLE edge_cache (
 *     id INTEGER PRIMARY KEY AUTOINCREMENT,
 *     payload TEXT NOT NULL,
 *     created_at INTEGER NOT NULL,
 *     synced INTEGER DEFAULT 0
 *   );
 */

void local_store_init(const char* db_path) {
    std::cout << "[Store] 打开 SQLite: " << db_path << std::endl;
    /* 实际: sqlite3_open(db_path, &db); CREATE TABLE IF NOT EXISTS ... */
}

void local_store_insert(const std::string& json) {
    std::cout << "[Store] INSERT: " << json.substr(0, 60) << "..." << std::endl;
    /* 实际: INSERT INTO edge_cache(payload, created_at) VALUES(?, unixepoch()) */
}

int local_store_count_unsynced() {
    /* 实际: SELECT COUNT(*) FROM edge_cache WHERE synced=0 */
    return 0;
}
