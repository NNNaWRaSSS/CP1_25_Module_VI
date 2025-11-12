cmake_minimum_required(VERSION 3.15)

project(SocketsHelloWorld LANGUAGES C)

add_executable(s server.c)
add_executable(c client.c)