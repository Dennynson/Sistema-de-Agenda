#ifndef AGENDA_EXCEPTIONS_AGENDA_EXCEPTIONS_H
#define AGENDA_EXCEPTIONS_AGENDA_EXCEPTIONS_H

#include <stdexcept>
#include <string>

namespace Agenda {

/**
 * @brief Exceção base para erros do sistema de agenda
 */
class AgendaException : public std::exception {
private:
    std::string message;

public:
    explicit AgendaException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

/**
 * @brief Exceção para eventos não encontrados
 */
class EventNotFoundException : public AgendaException {
public:
    explicit EventNotFoundException(int eventId) 
        : AgendaException("Event with ID " + std::to_string(eventId) + " not found") {}
};

/**
 * @brief Exceção para usuários não encontrados
 */
class UserNotFoundException : public AgendaException {
public:
    explicit UserNotFoundException(int userId)
        : AgendaException("User with ID " + std::to_string(userId) + " not found") {}
};

/**
 * @brief Exceção para categorias não encontradas
 */
class CategoryNotFoundException : public AgendaException {
public:
    explicit CategoryNotFoundException(int categoryId)
        : AgendaException("Category with ID " + std::to_string(categoryId) + " not found") {}
};

/**
 * @brief Exceção para erros de persistência
 */
class PersistenceException : public AgendaException {
public:
    explicit PersistenceException(const std::string& details)
        : AgendaException("Persistence error: " + details) {}
};

/**
 * @brief Exceção para dados inválidos
 */
class InvalidDataException : public AgendaException {
public:
    explicit InvalidDataException(const std::string& field, const std::string& reason)
        : AgendaException("Invalid " + field + ": " + reason) {}
};

} // namespace Agenda

#endif // AGENDA_EXCEPTIONS_AGENDA_EXCEPTIONS_H