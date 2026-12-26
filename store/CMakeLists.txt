cmake_minimum_required(VERSION 3.21)
project(micorid-store VERSION 0.7.0 LANGUAGES CXX)

include(CTest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core DBus Gui Qml Quick Test)
find_package(packagekitqt6 REQUIRED CONFIG)

qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(micorid-store
    src/main.cpp
    src/softwarecatalogmodel.cpp
    src/softwarecatalogmodel.h
    src/flatpakcatalogmodel.cpp
    src/flatpakcatalogmodel.h
    src/unifiedcatalogmodel.cpp
    src/unifiedcatalogmodel.h
    src/softwaretransactioncontroller.cpp
    src/softwaretransactioncontroller.h
    src/flatpaktransactioncontroller.cpp
    src/flatpaktransactioncontroller.h
    src/updatediscoverycontroller.cpp
    src/updatediscoverycontroller.h
    src/updatetransactioncontroller.cpp
    src/updatetransactioncontroller.h
)

set_source_files_properties(src/qml/Main.qml PROPERTIES QT_RESOURCE_ALIAS Main.qml)

qt_add_qml_module(micorid-store
    URI Micorid.Store
    VERSION 1.0
    QML_FILES
        src/qml/Main.qml
)

target_link_libraries(micorid-store PRIVATE
    Qt6::Core
    Qt6::DBus
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    PK::packagekitqt6
)

install(TARGETS micorid-store
    RUNTIME DESTINATION bin
)

if(BUILD_TESTING)
    qt_add_executable(tst_flatpaktransactioncontroller
        tests/tst_flatpaktransactioncontroller.cpp
        src/flatpaktransactioncontroller.cpp
        src/flatpaktransactioncontroller.h
    )
    target_include_directories(tst_flatpaktransactioncontroller PRIVATE src)
    target_link_libraries(tst_flatpaktransactioncontroller PRIVATE
        Qt6::Core
        Qt6::Test
    )
    add_test(NAME flatpak-transaction-controller COMMAND tst_flatpaktransactioncontroller)

    qt_add_executable(tst_flatpakcatalogmodel
        tests/tst_flatpakcatalogmodel.cpp
        src/flatpakcatalogmodel.cpp
        src/flatpakcatalogmodel.h
    )
    target_include_directories(tst_flatpakcatalogmodel PRIVATE src)
    target_link_libraries(tst_flatpakcatalogmodel PRIVATE
        Qt6::Core
        Qt6::Test
    )
    add_test(NAME flatpak-catalog-model COMMAND tst_flatpakcatalogmodel)

    qt_add_executable(tst_updatetransactioncontroller
        tests/tst_updatetransactioncontroller.cpp
        src/updatetransactioncontroller.cpp
        src/updatetransactioncontroller.h
    )
    target_include_directories(tst_updatetransactioncontroller PRIVATE src)
    target_link_libraries(tst_updatetransactioncontroller PRIVATE
        Qt6::Core
        Qt6::Test
        PK::packagekitqt6
    )
    add_test(NAME update-transaction-controller COMMAND tst_updatetransactioncontroller)
endif()
