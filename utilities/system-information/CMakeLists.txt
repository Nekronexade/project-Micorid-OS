cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Qml Quick)
qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(micorid-system-information
    src/main.cpp
    src/SystemInformationProvider.cpp
    src/SystemInformationProvider.h
)

qt_add_qml_module(micorid-system-information
    URI Micorid.Utilities.SystemInformation
    VERSION 1.0
    QML_FILES
        qml/Main.qml
)

target_link_libraries(micorid-system-information PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
)

install(TARGETS micorid-system-information
    RUNTIME DESTINATION bin
)
install(FILES data/org.micorid.system-information.desktop
    DESTINATION share/applications
)

if(BUILD_TESTING)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Test)
    qt_add_executable(test-system-information
        tests/tst_SystemInformationProvider.cpp
        src/SystemInformationProvider.cpp
        src/SystemInformationProvider.h
    )
    target_link_libraries(test-system-information PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME system-information-provider COMMAND test-system-information)
endif()
