cmake_minimum_required(VERSION 3.16)
project(LeagueSimulator LANGUAGES CXX)

find_package(SQLite3 REQUIRED)

add_executable(LeagueSimulator
    main.cpp
    Team.cpp
    campionato.cpp
    console_ui.cpp
    application/CampionatoService.cpp
    infrastructure/Database.cpp
)
target_compile_features(LeagueSimulator PRIVATE cxx_std_17)
target_link_libraries(LeagueSimulator PRIVATE SQLite::SQLite3)
set_target_properties(LeagueSimulator PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
