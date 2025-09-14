cmake_minimum_required(VERSION 3.16)
project(ws_server CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Messages CONFIG REQUIRED)
find_package(Protobuf REQUIRED)
find_package(Threads REQUIRED)

find_path(WEBSOCKETPP_INCLUDE_DIR websocketpp/server.hpp)
find_path(ASIO_INCLUDE_DIR asio.hpp)

add_executable(ws_server src/server.cpp)

target_include_directories(ws_server PRIVATE
  ${WEBSOCKETPP_INCLUDE_DIR}
  ${ASIO_INCLUDE_DIR}
)

target_compile_definitions(ws_server PRIVATE ASIO_STANDALONE)

target_link_libraries(ws_server PRIVATE
  Messages::messages
  Threads::Threads
)
