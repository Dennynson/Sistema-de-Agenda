#include "domain/User.h"
#include "exceptions/AgendaExceptions.h"
#include <regex>

static int nextUserId = 1;

// Função para resetar contador (útil para testes)
void resetUserIdCounter() {
    nextUserId = 1;
}

User::User(const std::string& name, const std::string& email) 
    : id(nextUserId++), name(name), email(email) {
    
    // Validação do nome
    if (name.empty() || name.length() > 100) {
        throw Agenda::InvalidDataException("name", "Name cannot be empty or longer than 100 characters");
    }
    
    // Validação básica do email
    std::regex emailPattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    if (!std::regex_match(email, emailPattern)) {
        throw Agenda::InvalidDataException("email", "Invalid email format");
    }
}

// Construtor para carregar dados salvos (com ID específico)
User::User(int id, const std::string& name, const std::string& email) 
    : id(id), name(name), email(email) {
    
    // Atualizar contador se necessário para evitar conflitos
    if (id >= nextUserId) {
        nextUserId = id + 1;
    }
    
    // Validação do nome
    if (name.empty() || name.length() > 100) {
        throw Agenda::InvalidDataException("name", "Name cannot be empty or longer than 100 characters");
    }
    
    // Validação básica do email
    std::regex emailPattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    if (!std::regex_match(email, emailPattern)) {
        throw Agenda::InvalidDataException("email", "Invalid email format");
    }
}

int User::getId() const {
    return id;
}

const std::string& User::getName() const {
    return name;
}

const std::string& User::getEmail() const {
    return email;
}

void User::setEmail(const std::string& newEmail) {
    // Validação básica do email
    std::regex emailPattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    if (!std::regex_match(newEmail, emailPattern)) {
        throw Agenda::InvalidDataException("email", "Invalid email format");
    }
    this->email = newEmail;
}

bool User::operator==(const User& other) const {
    return id == other.id;
}

std::string User::toString() const {
    return "User{ID: " + std::to_string(id) + 
           ", Name: '" + name + 
           "', Email: '" + email + "'}";
}