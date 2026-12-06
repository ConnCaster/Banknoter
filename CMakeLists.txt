cmake_minimum_required(VERSION 4.0)
project(Banknoter)

set(CMAKE_CXX_STANDARD 23)

# Включаем поддержку Qt
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS ui)

find_package(Qt6 COMPONENTS Core Gui Widgets REQUIRED)

add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/thirdparty/SQLiteCpp)

list(APPEND ${PROJECT_NAME}_GUI_SOURCES
    src/MainWindow.cpp
    src/BanknotesWindow.cpp
)

list(APPEND ${PROJECT_NAME}_GUI_INCLUDES
    include/MainWindow.h
    include/BanknotesWindow.h
)

list(APPEND ${PROJECT_NAME}_GUI_UI
    ui/MainWindow.ui
    ui/BanknotesWindow.ui
)


add_executable(Banknoter
    main.cpp
    ${${PROJECT_NAME}_GUI_SOURCES}
    ${${PROJECT_NAME}_GUI_INCLUDES}
    ${${PROJECT_NAME}_GUI_UI}
    resources/resources.qrc

    src/core/database/db_manager.cpp
)

target_include_directories(Banknoter PRIVATE
    include
)

target_link_libraries(Banknoter
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    SQLiteCpp
    sqlite3
)
