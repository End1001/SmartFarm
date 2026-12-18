cmake_minimum_required(VERSION 3.16)
project(SmartFarm VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(SMARTFARM_BUILD_TESTS "Build Catch2 v2 unit tests" ON)

find_package(SFML 2.6 COMPONENTS graphics window system QUIET)

if(NOT SFML_FOUND)
    message(STATUS "SFML 2.6 not found on system, fetching SFML 2.6.2 via FetchContent")
    include(FetchContent)
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG        2.6.2
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(SFML)
else()
    message(STATUS "Found SFML ${SFML_VERSION}")
endif()

add_library(common INTERFACE)
target_include_directories(common SYSTEM INTERFACE
    "${CMAKE_SOURCE_DIR}/include"
)
target_include_directories(common INTERFACE
    "${CMAKE_SOURCE_DIR}/src"
)

add_library(warnings INTERFACE)
if(MSVC)
    target_compile_options(warnings INTERFACE /W4)
else()
    target_compile_options(warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

function(add_smartfarm_module TARGET_NAME MODULE_DIR)
    file(GLOB_RECURSE MODULE_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/src/${MODULE_DIR}/*.cpp"
    )
    if(MODULE_SOURCES)
        add_library(${TARGET_NAME} STATIC ${MODULE_SOURCES})
        target_link_libraries(${TARGET_NAME} PUBLIC common PRIVATE warnings)
    else()
        add_library(${TARGET_NAME} INTERFACE)
        target_link_libraries(${TARGET_NAME} INTERFACE common)
    endif()
endfunction()

function(link_smartfarm_deps TARGET_NAME)
    get_target_property(TARGET_TYPE ${TARGET_NAME} TYPE)
    if(TARGET_TYPE STREQUAL "INTERFACE_LIBRARY")
        target_link_libraries(${TARGET_NAME} INTERFACE ${ARGN})
    else()
        target_link_libraries(${TARGET_NAME} PUBLIC ${ARGN})
    endif()
endfunction()

function(copy_sfml_dlls TARGET_NAME)
    if(WIN32 AND TARGET sfml-graphics)
        get_target_property(SFML_GFX_TYPE sfml-graphics TYPE)
        if(SFML_GFX_TYPE STREQUAL "SHARED_LIBRARY")
            add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    $<TARGET_FILE:sfml-graphics>
                    $<TARGET_FILE:sfml-window>
                    $<TARGET_FILE:sfml-system>
                    $<TARGET_FILE_DIR:${TARGET_NAME}>
            )
        endif()
    endif()
endfunction()

add_smartfarm_module(model       model)
add_smartfarm_module(engine      engine)
add_smartfarm_module(persistence persistence)
add_smartfarm_module(ui          ui)

link_smartfarm_deps(engine      model)
link_smartfarm_deps(persistence model)
link_smartfarm_deps(ui          model sfml-graphics sfml-window sfml-system)

file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/app/*.cpp"
)

if(APP_SOURCES)
    add_executable(SmartFarm ${APP_SOURCES})
    target_link_libraries(SmartFarm PRIVATE
        model
        engine
        persistence
        ui
        warnings
    )
    copy_sfml_dlls(SmartFarm)
else()
    message(WARNING "No .cpp files found in src/app/")
endif()

if(SMARTFARM_BUILD_TESTS)
    enable_testing()

    set(TEST_MAIN_FILE "${CMAKE_SOURCE_DIR}/tests/main.cpp")
    if(EXISTS "${TEST_MAIN_FILE}")
        add_library(catch_main STATIC "${TEST_MAIN_FILE}")
        target_link_libraries(catch_main PUBLIC common)

        function(add_smartfarm_test TEST_TARGET TEST_DIR)
            set(EXTRA_LIBS ${ARGN})
            file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS
                "${CMAKE_SOURCE_DIR}/tests/${TEST_DIR}/*.cpp"
            )
            if(TEST_SOURCES)
                add_executable(${TEST_TARGET} ${TEST_SOURCES})
                target_link_libraries(${TEST_TARGET} PRIVATE catch_main ${EXTRA_LIBS} common warnings)
                add_test(NAME ${TEST_TARGET} COMMAND ${TEST_TARGET})
                if("ui" IN_LIST EXTRA_LIBS)
                    copy_sfml_dlls(${TEST_TARGET})
                endif()
            endif()
        endfunction()

        add_smartfarm_test(test_model       model       model)
        add_smartfarm_test(test_engine      engine      engine model)
        add_smartfarm_test(test_persistence persistence persistence model)
        add_smartfarm_test(test_ui          ui          ui model)
        add_smartfarm_test(test_app         app         model engine persistence ui)

        file(GLOB_RECURSE ALL_TEST_SOURCES CONFIGURE_DEPENDS
            "${CMAKE_SOURCE_DIR}/tests/*.cpp"
        )
        list(REMOVE_ITEM ALL_TEST_SOURCES "${TEST_MAIN_FILE}")

        if(ALL_TEST_SOURCES)
            add_executable(SmartFarmTests ${ALL_TEST_SOURCES})
            target_link_libraries(SmartFarmTests PRIVATE
                catch_main
                model
                engine
                persistence
                ui
                common
                warnings
            )
            copy_sfml_dlls(SmartFarmTests)
        endif()
    else()
        message(STATUS "tests/main.cpp not found, skipping test targets")
    endif()
endif()
