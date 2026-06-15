cmake_minimum_required(VERSION 3.20)
project(modbus_sim LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig)
pkg_check_modules(LIBSERIAL libserial)

add_executable(modbus_sim
    src/main.cpp
    src/modbus_master.cpp
    src/modbus_slave.cpp
    src/device_sim.cpp
)
target_include_directories(modbus_sim PRIVATE src)
if(LIBSERIAL_FOUND)
    target_include_directories(modbus_sim PRIVATE ${LIBSERIAL_INCLUDE_DIRS})
    target_link_libraries(modbus_sim ${LIBSERIAL_LIBRARIES})
endif()
