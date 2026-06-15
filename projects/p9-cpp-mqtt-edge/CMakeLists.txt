cmake_minimum_required(VERSION 3.20)
project(mqtt_edge LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
find_package(PkgConfig REQUIRED)
pkg_check_modules(MOSQUITTO REQUIRED libmosquitto)
pkg_check_modules(SQLITE3   REQUIRED sqlite3)
pkg_check_modules(NLOHMANN  REQUIRED nlohmann_json)

add_executable(mqtt_edge
    src/main.cpp
    src/collector.cpp
    src/reporter.cpp
    src/local_store.cpp
)
target_include_directories(mqtt_edge PRIVATE src ${MOSQUITTO_INCLUDE_DIRS} ${SQLITE3_INCLUDE_DIRS})
target_link_libraries(mqtt_edge ${MOSQUITTO_LIBRARIES} ${SQLITE3_LIBRARIES})
