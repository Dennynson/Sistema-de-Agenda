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

# Group headers for IDE organization
source_group("Domain" FILES ${DOMAIN_HEADERS})
source_group("Interfaces" FILES ${INTERFACE_HEADERS})
source_group("Persistence" FILES ${PERSISTENCE_HEADERS})
source_group("GUI" FILES ${GUI_HEADERS})

# Create a header-only library
add_library(AgendaHeaders INTERFACE)

target_sources(AgendaHeaders INTERFACE
    ${DOMAIN_HEADERS}
    ${INTERFACE_HEADERS}
    ${PERSISTENCE_HEADERS}
    ${GUI_HEADERS}
)

target_include_directories(AgendaHeaders INTERFACE
    ${CMAKE_SOURCE_DIR}/include
)

# Link Qt6 if available
if(Qt6_FOUND)
    target_link_libraries(AgendaHeaders INTERFACE
        Qt6::Core
        Qt6::Widgets
    )
    message(STATUS "Qt6 found - GUI headers will work properly")
else()
    message(STATUS "Qt6 not found - GUI headers for architecture demonstration only")
endif()

# Set compiler warnings for good practices
if(MSVC)
    target_compile_options(AgendaHeaders INTERFACE /W4)
else()
    target_compile_options(AgendaHeaders INTERFACE 
        -Wall -Wextra -Wpedantic
    )
endif()

# Modern C++ features
target_compile_features(AgendaHeaders INTERFACE cxx_std_17)

# Print configuration information
message(STATUS "=== Agenda Project ===")
message(STATUS "CMake version: ${CMAKE_VERSION}")
message(STATUS "C++ Standard: C++${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Headers included:")
message(STATUS "  - Domain: ${DOMAIN_HEADERS}")
message(STATUS "  - Interfaces: ${INTERFACE_HEADERS}")
message(STATUS "  - Persistence: ${PERSISTENCE_HEADERS}")
message(STATUS "  - GUI: ${GUI_HEADERS}")

# Installation rules for headers
install(DIRECTORY include/ 
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
    PATTERN "*.hpp"
)