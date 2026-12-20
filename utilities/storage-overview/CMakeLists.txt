cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Qml Quick)
qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(micorid-storage-overview
    src/main.cpp
    src/StorageOverviewProvider.cpp
    src/StorageOverviewProvider.h
)

qt_add_qml_module(micorid-storage-overview
    URI Micorid.Utilities.StorageOverview
    VERSION 1.0
    QML_FILES
        qml/Main.qml
)

target_link_libraries(micorid-storage-overview PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
)

install(TARGETS micorid-storage-overview
    RUNTIME DESTINATION bin
)
install(FILES data/org.micorid.storage-overview.desktop
    DESTINATION share/applications
)

if(BUILD_TESTING)
    find_package(Qt6 6.5 REQUIRED COMPONENTS Test)
    qt_add_executable(test-storage-overview
        tests/tst_StorageOverviewProvider.cpp
        src/StorageOverviewProvider.cpp
        src/StorageOverviewProvider.h
    )
    target_link_libraries(test-storage-overview PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME storage-overview-provider COMMAND test-storage-overview)
endif()
