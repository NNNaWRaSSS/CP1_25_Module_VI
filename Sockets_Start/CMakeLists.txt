cmake_minimum_required(VERSION 3.20)

project(icp1_s19)

add_executable(hello Hello_Network.c)
add_executable(det Network_Detective.c)
add_executable(mping Mini_Ping.c)
add_executable(echoS Echo_Server.c)
add_executable(chatS Chat_Server.c)
add_executable(chatC Chat_Client.c)

