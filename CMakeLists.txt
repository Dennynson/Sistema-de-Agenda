cmake_minimum_required(VERSION 3.16)

project(Agenda VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find required Qt6 components
find_package(Qt6 QUIET COMPONENTS Core Widgets)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Header files - Architecture demonstration
set(DOMAIN_HEADERS
    include/domain/Event.h
    include/domain/User.h
    include/domain/Category.h
    include/domain/Recurrence.h
)

set(INTERFACE_HEADERS
    include/interfaces/IEventRepository.h
    include/interfaces/ICategoryRepository.h
    include/interfaces/IUserRepository.h
    include/interfaces/ICalendarService.h
)

set(PERSISTENCE_HEADERS
    include/persistence/FileEventRepository.h
    include/persistence/FileCategoryRepository.h
    include/persistence/FileUserRepository.h
    include/persistence/CalendarService.h
)

set(GUI_HEADERS
    include/gui/MainWindow.h
    include/gui/CalendarWidget.h
    include/gui/EventFormDialog.h
)

# Exception headers
set(EXCEPTION_HEADERS
    include/exceptions/AgendaExceptions.h
)

# Source files for Etapa 2 - Implementation
set(DOMAIN_SOURCES
    src/domain/User.cpp
    src/domain/Category.cpp
    src/domain/Recurrence.cpp
    src/domain/Event.cpp
)

set(PERSISTENCE_SOURCES
    src/persistence/FileUserRepository.cpp
    src/persistence/FileCategoryRepository.cpp
    src/persistence/FileEventRepository.cpp
    src/persistence/CalendarService.cpp
)

# Main application
set(MAIN_SOURCE
    src/main.cpp
)

# Group files for IDE organization
source_group("Headers\\Domain" FILES ${DOMAIN_HEADERS})
source_group("Headers\\Interfaces" FILES ${INTERFACE_HEADERS})
source_group("Headers\\Persistence" FILES ${PERSISTENCE_HEADERS})
source_group("Headers\\GUI" FILES ${GUI_HEADERS})
source_group("Headers\\Exceptions" FILES ${EXCEPTION_HEADERS})
source_group("Sources\\Domain" FILES ${DOMAIN_SOURCES})
source_group("Sources\\Persistence" FILES ${PERSISTENCE_SOURCES})
source_group("Sources" FILES ${MAIN_SOURCE})

# Create executable for Etapa 2
add_executable(agenda
    ${MAIN_SOURCE}
    ${DOMAIN_SOURCES}
    ${PERSISTENCE_SOURCES}
    ${DOMAIN_HEADERS}
    ${INTERFACE_HEADERS}
    ${PERSISTENCE_HEADERS}
    ${EXCEPTION_HEADERS}
)

# Include directories
target_include_directories(agenda PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

# Optional: Create header-only library for compatibility with Etapa 1
add_library(AgendaHeaders INTERFACE)
target_sources(AgendaHeaders INTERFACE
    ${DOMAIN_HEADERS}
    ${INTERFACE_HEADERS}
    ${PERSISTENCE_HEADERS}
    ${GUI_HEADERS}
    ${EXCEPTION_HEADERS}
)
target_include_directories(AgendaHeaders INTERFACE
    ${CMAKE_SOURCE_DIR}/include
)

# Note: GUI headers still require Qt6 but are not compiled in Etapa 2
if(Qt6_FOUND)
    message(STATUS "Qt6 found - Available for future GUI implementation")
else()
    message(STATUS "Qt6 not found - CLI-only version (Etapa 2)")
endif()

# Set compiler warnings for executable
if(MSVC)
    target_compile_options(agenda PRIVATE /W4)
    target_compile_options(AgendaHeaders INTERFACE /W4)
else()
    target_compile_options(agenda PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(AgendaHeaders INTERFACE -Wall -Wextra -Wpedantic)
endif()

# Modern C++ features for both targets
target_compile_features(agenda PRIVATE cxx_std_17)
target_compile_features(AgendaHeaders INTERFACE cxx_std_17)

# Create data directory for persistence files
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/data)

# Print configuration information
# Print configuration information
message(STATUS "=== Agenda Project - Etapa 2 ===")
message(STATUS "CMake version: ${CMAKE_VERSION}")
message(STATUS "C++ Standard: C++${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Build type: CLI Executable")
message(STATUS "Target: agenda")
message(STATUS "Sources: ${DOMAIN_SOURCES} ${PERSISTENCE_SOURCES}")
message(STATUS "Data directory: ${CMAKE_BINARY_DIR}/data")
message(STATUS "")
message(STATUS "After build, run tests with: ./agenda -> Option 10")
message(STATUS "Full CLI demo available with all menu options")

# Installation rules
install(TARGETS agenda DESTINATION bin)
install(DIRECTORY include/ 
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)