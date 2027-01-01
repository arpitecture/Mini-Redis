cmake_minimum_required(VERSION 3.16)
project(MiniRedis CXX)                  

set(CMAKE_CXX_STANDARD 17)              
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(mini_redis               
    mp.cpp
    KeyValueStore.cpp
)
find_package(Threads REQUIRED)

add_executable(mini_redis_server
    server.cpp
    KeyValueStore.cpp
)
target_link_libraries(mini_redis_server PRIVATE Threads::Threads)