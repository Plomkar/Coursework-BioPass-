cmake_minimum_required(VERSION 3.21)
project(BioPass LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(OpenSSL REQUIRED)

add_executable(biopass
    src/main.cpp
    src/models/member.h
    src/data/memberrepository.h src/data/memberrepository.cpp
    src/services/authservice.h src/services/authservice.cpp
    src/services/biometricservice.h src/services/biometricservice.cpp
    src/services/jsonservice.h src/services/jsonservice.cpp
    src/ui/logindialog.h src/ui/logindialog.cpp
    src/ui/memberdialog.h src/ui/memberdialog.cpp
    src/ui/mainwindow.h src/ui/mainwindow.cpp
)

target_include_directories(biopass PRIVATE src)
target_link_libraries(biopass PRIVATE Qt6::Widgets OpenSSL::Crypto)
