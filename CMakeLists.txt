cmake_minimum_required(VERSION 3.28)
project(pse25 C)

set(CMAKE_C_STANDARD 11)

find_package(OpenSSL REQUIRED)

add_executable(pse25
        src/echo_server.c
        src/httplib.c
        src/request/request.c
        src/response/response.c
        src/httpfile/httpfile.c
        src/base64/base64.c
        src/authentication/authentication.c
)

target_link_libraries(pse25 PRIVATE OpenSSL::SSL OpenSSL::Crypto)