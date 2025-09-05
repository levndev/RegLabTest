cmake_minimum_required(VERSION 3.5)

project(RegLabTest VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(DISTR_DIR distr)
set(RESOURCE_FILE ${CMAKE_CURRENT_BINARY_DIR}/resources.qrc)

file(GLOB_RECURSE DISTR_FILES RELATIVE "${CMAKE_CURRENT_LIST_DIR}/${DISTR_DIR}" "${DISTR_DIR}/*.deb")

file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/${DISTR_DIR}")

file(WRITE ${RESOURCE_FILE} "<RCC>\n")
file(APPEND ${RESOURCE_FILE} "<qresource prefix=\"/\">\n")

foreach(DISTR_FILE ${DISTR_FILES})
    configure_file(
        ${CMAKE_CURRENT_LIST_DIR}/${DISTR_DIR}/${DISTR_FILE}
        ${CMAKE_CURRENT_BINARY_DIR}/${DISTR_DIR}/${DISTR_FILE}
        COPYONLY)
    file(APPEND ${RESOURCE_FILE} "<file>${DISTR_DIR}/${DISTR_FILE}</file>\n")
endforeach()

file(APPEND ${RESOURCE_FILE} "</qresource>\n")
file(APPEND ${RESOURCE_FILE} "</RCC>\n")

find_package(Qt5 REQUIRED COMPONENTS Widgets)

file(GLOB_RECURSE PROJECT_HEADERS "include/*")
file(GLOB_RECURSE PROJECT_SOURCES "src/*")

add_executable(${PROJECT_NAME} ${PROJECT_HEADERS} ${PROJECT_SOURCES} ${RESOURCE_FILE})

target_compile_definitions(${PROJECT_NAME} PRIVATE DISTR_DIR=${DISTR_DIR})

target_include_directories(${PROJECT_NAME} PUBLIC "include")

target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Widgets)
