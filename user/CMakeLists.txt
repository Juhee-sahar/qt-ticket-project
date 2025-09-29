cmake_minimum_required(VERSION 3.19)
project(user LANGUAGES CXX)

find_package(OpenCV REQUIRED)

find_package(Qt6 6.5 REQUIRED COMPONENTS
    Core
    Widgets
    Sql
)
# pkg-config 사용
find_package(PkgConfig REQUIRED)

# OpenCV, libqrencode pkg-config로 찾기
pkg_check_modules(OpenCV REQUIRED opencv4)
pkg_check_modules(QRENCODE REQUIRED libqrencode)

qt_standard_project_setup()

qt_add_executable(user

    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    toolbar.h toolbar.cpp toolbar.ui
    searchper.h searchper.cpp searchper.ui
    login.h login.cpp login.ui
    joinuser.h joinuser.cpp joinuser.ui
    mypage.h mypage.cpp mypage.ui
    checkticket.h checkticket.cpp checkticket.ui
    perinfo.h perinfo.cpp perinfo.ui
    payment.h payment.cpp payment.ui

    common.h
    databasemanager.h
    sessionmanager.h
    cameracapture.h cameracapture.cpp cameracapture.ui
    qrcreator.h qrcreator.cpp


)

# OpenCV, libqrencode 헤더 포함 경로 추가
target_include_directories(user PRIVATE
    ${OpenCV_INCLUDE_DIRS}
    ${QRENCODE_INCLUDE_DIRS}
)

target_link_libraries(user
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Sql
        ${OpenCV_LIBRARIES}
        ${QRENCODE_LIBRARIES}
)


include(GNUInstallDirs)

install(TARGETS user
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET user
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
