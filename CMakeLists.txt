cmake_minimum_required(VERSION 3.16)
project(SistemaAgenda VERSION 3.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Qt6 configuration - OBRIGATÓRIO para Etapa 3
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# Enable Qt6 MOC, UIC, RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Header files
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

set(EXCEPTION_HEADERS
    include/exceptions/AgendaExceptions.h
)

# Source files - Backend (compartilhado entre CLI e GUI)
set(BACKEND_SOURCES
    src/domain/User.cpp
    src/domain/Category.cpp
    src/domain/Recurrence.cpp
    src/domain/Event.cpp
    src/persistence/FileUserRepository.cpp
    src/persistence/FileCategoryRepository.cpp
    src/persistence/FileEventRepository.cpp
    src/persistence/CalendarService.cpp
)

# GUI source files - NOVO para Etapa 3
set(GUI_SOURCES
    src/gui/main_gui.cpp
    src/gui/MainWindow.cpp
    src/gui/CalendarWidget.cpp
    src/gui/EventFormDialog.cpp
)

# Group files for IDE organization
source_group("Headers\\Domain" FILES ${DOMAIN_HEADERS})
source_group("Headers\\Interfaces" FILES ${INTERFACE_HEADERS})
source_group("Headers\\Persistence" FILES ${PERSISTENCE_HEADERS})
source_group("Headers\\GUI" FILES ${GUI_HEADERS})
source_group("Headers\\Exceptions" FILES ${EXCEPTION_HEADERS})
source_group("Sources\\Backend" FILES ${BACKEND_SOURCES})
source_group("Sources\\GUI" FILES ${GUI_SOURCES})

# EXECUTÁVEL CLI (mantém funcionalidade da Etapa 2)
add_executable(agenda_cli
    src/main.cpp
    ${BACKEND_SOURCES}
    ${DOMAIN_HEADERS}
    ${INTERFACE_HEADERS}
    ${PERSISTENCE_HEADERS}
    ${EXCEPTION_HEADERS}
)

target_include_directories(agenda_cli PRIVATE ${CMAKE_SOURCE_DIR}/include)

# EXECUTÁVEL GUI (novo - Etapa 3)
add_executable(agenda_gui
    ${GUI_SOURCES}
    ${BACKEND_SOURCES}
    ${GUI_HEADERS}
    ${DOMAIN_HEADERS}
    ${INTERFACE_HEADERS}
    ${PERSISTENCE_HEADERS}
    ${EXCEPTION_HEADERS}
)

target_include_directories(agenda_gui PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Link Qt6 libraries to GUI executable
target_link_libraries(agenda_gui Qt6::Core Qt6::Widgets)

# Set GUI as default executable for IDEs
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT agenda_gui)

# Compiler warnings
if(MSVC)
    target_compile_options(agenda_cli PRIVATE /W4)
    target_compile_options(agenda_gui PRIVATE /W4)
else()
    target_compile_options(agenda_cli PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(agenda_gui PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Modern C++ features
target_compile_features(agenda_cli PRIVATE cxx_std_17)
target_compile_features(agenda_gui PRIVATE cxx_std_17)

# Create data directory
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/data)

# Print configuration
message(STATUS "=== Sistema de Agenda - Etapa 3 (GUI) ===")
message(STATUS "CMake version: ${CMAKE_VERSION}")
message(STATUS "Qt6 version: ${Qt6_VERSION}")
message(STATUS "C++ Standard: C++${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "")
message(STATUS "Executáveis configurados:")
message(STATUS "  - agenda_cli: Interface linha de comando (Etapa 2)")
message(STATUS "  - agenda_gui: Interface gráfica Qt6 (Etapa 3)")
message(STATUS "")
message(STATUS "Para compilar:")
message(STATUS "  cmake -B build")
message(STATUS "  cmake --build build")
message(STATUS "")
message(STATUS "Para executar:")
message(STATUS "  ./build/agenda_gui.exe  # Interface gráfica")
message(STATUS "  ./build/agenda_cli.exe  # Interface CLI")
message(STATUS "")
message(STATUS "Data directory: ${CMAKE_BINARY_DIR}/data")

# Installation rules
install(TARGETS agenda_cli agenda_gui DESTINATION bin)
install(DIRECTORY include/ 
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)