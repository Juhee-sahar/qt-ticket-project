cmake_minimum_required(VERSION 3.19)
project(admin LANGUAGES CXX)

find_package(OpenCV REQUIRED)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Sql)

# pkg-config 사용
find_package(PkgConfig REQUIRED)

# OpenCV, libqrencode pkg-config로 찾기
pkg_check_modules(OpenCV REQUIRED opencv4)
pkg_check_modules(QRENCODE REQUIRED libqrencode)

qt_standard_project_setup()

qt_add_executable(admin
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    toolbar.h toolbar.cpp toolbar.ui
    dashboard.h dashboard.cpp dashboard.ui
    login.h login.cpp login.ui
    manageperfomance.h manageperfomance.cpp manageperfomance.ui
    addperfomance.h addperfomance.cpp addperfomance.ui
    checkticket.h checkticket.cpp checkticket.ui

    databasemanager.h
    common.h
    sessionmanager.h
)

# OpenCV, libqrencode 헤더 포함 경로 추가
target_include_directories(admin PRIVATE
    ${OpenCV_INCLUDE_DIRS}
    ${QRENCODE_INCLUDE_DIRS}
)

target_link_libraries(admin
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Sql
        ${OpenCV_LIBRARIES}
        ${QRENCODE_LIBRARIES}
)

include(GNUInstallDirs)

install(TARGETS admin
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET admin
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
