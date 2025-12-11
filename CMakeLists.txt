cmake_minimum_required(VERSION 4.0)
project(ClientManager)

set(CMAKE_CXX_STANDARD 20)

set(PostgreSQL_INCLUDE_DIR "C:/Soft/PostgreSQL/include")
set(PostgreSQL_LIBRARY "C:/Soft/PostgreSQL/lib/libpq.lib")

include_directories(${PostgreSQL_INCLUDE_DIR})

add_executable(ClientManager main.cpp)

target_link_libraries(ClientManager ${PostgreSQL_LIBRARY})
