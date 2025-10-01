#ifndef AGENDA_DOMAIN_USER_H
#define AGENDA_DOMAIN_USER_H

#include <string>

/**
 * @brief Representa um usuário da agenda
 */
class User {
private:
    int id;
    std::string name;
    std::string email;

public:
    // Construtor básico
    User(const std::string& name, const std::string& email);

    // Construtor para carregar dados salvos (com ID específico)
    User(int id, const std::string& name, const std::string& email);

    // Getters essenciais
    int getId() const;
    const std::string& getName() const;
    const std::string& getEmail() const;

    // Setter básico  
    void setEmail(const std::string& email);

    // Operador de comparação
    bool operator==(const User& other) const;
    
    // Método toString
    std::string toString() const;
};

#endif // AGENDA_DOMAIN_USER_H