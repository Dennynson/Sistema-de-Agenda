#include "persistence/FileUserRepository.h"
#include "domain/User.h"
#include "exceptions/AgendaExceptions.h"
#include <fstream>
#include <sstream>
#include <algorithm>

FileUserRepository::FileUserRepository(const std::string& filePath) 
    : filePath(filePath) {
    // Criar arquivo se não existir
    std::ifstream file(filePath);
    if (!file.good()) {
        std::ofstream newFile(filePath);
        if (!newFile.good()) {
            throw Agenda::PersistenceException("Cannot create users file: " + filePath);
        }
        newFile << "[]"; // JSON array vazio
        newFile.close();
    }
}

int FileUserRepository::save(const User& user) {
    try {
        auto users = findAll();
        
        // Verificar se email já existe
        for (const auto& existingUser : users) {
            if (existingUser->getEmail() == user.getEmail() && 
                existingUser->getId() != user.getId()) {
                throw Agenda::InvalidDataException("email", "Email already exists");
            }
        }
        
        // Verificar se é update ou insert
        bool isUpdate = false;
        for (auto& existingUser : users) {
            if (existingUser->getId() == user.getId()) {
                // Update: substituir usuário existente
                *existingUser = user;
                isUpdate = true;
                break;
            }
        }
        
        if (!isUpdate) {
            // Insert: adicionar novo usuário
            users.push_back(std::make_shared<User>(user));
        }
        
        saveAll(users);
        return user.getId();
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to save user: " + std::string(e.what()));
    }
}

std::shared_ptr<User> FileUserRepository::findById(int userId) const {
    try {
        auto users = findAll();
        auto it = std::find_if(users.begin(), users.end(),
            [userId](const std::shared_ptr<User>& user) {
                return user->getId() == userId;
            });
        
        return (it != users.end()) ? *it : nullptr;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to find user by ID: " + std::string(e.what()));
    }
}

std::shared_ptr<User> FileUserRepository::findByEmail(const std::string& email) const {
    try {
        auto users = findAll();
        auto it = std::find_if(users.begin(), users.end(),
            [&email](const std::shared_ptr<User>& user) {
                return user->getEmail() == email;
            });
        
        return (it != users.end()) ? *it : nullptr;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to find user by email: " + std::string(e.what()));
    }
}

std::vector<std::shared_ptr<User>> FileUserRepository::findAll() const {
    try {
        std::vector<std::shared_ptr<User>> users;
        
        std::ifstream file(filePath);
        if (!file.good()) {
            return users; // Arquivo não existe, retorna lista vazia
        }
        
        std::string line;
        while (std::getline(file, line)) {
            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);
            
            if (line.empty() || line == "[" || line == "]") continue;
            
            // Remover vírgula no final se existir
            if (line.back() == ',') {
                line.pop_back();
            }
            
            auto user = parseUserFromJson(line);
            if (user) {
                users.push_back(user);
            }
        }
        
        return users;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to load users: " + std::string(e.what()));
    }
}

bool FileUserRepository::remove(int userId) {
    try {
        auto users = findAll();
        auto originalSize = users.size();
        
        users.erase(std::remove_if(users.begin(), users.end(),
            [userId](const std::shared_ptr<User>& user) {
                return user->getId() == userId;
            }), users.end());
        
        if (users.size() < originalSize) {
            saveAll(users);
            return true;
        }
        
        return false;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to remove user: " + std::string(e.what()));
    }
}

// Método auxiliar para parsing JSON simples
std::shared_ptr<User> FileUserRepository::parseUserFromJson(const std::string& jsonLine) const {
    try {
        // Parse JSON simples: {"id":1,"name":"João","email":"joao@email.com"}
        std::string line = jsonLine;
        
        if (line.front() == '{') line = line.substr(1);
        if (line.back() == '}') line.pop_back();
        
        int id = 0;
        std::string name, email;
        
        std::istringstream ss(line);
        std::string token;
        
        while (std::getline(ss, token, ',')) {
            auto colonPos = token.find(':');
            if (colonPos == std::string::npos) continue;
            
            std::string key = token.substr(0, colonPos);
            std::string value = token.substr(colonPos + 1);
            
            // Remover aspas e espaços
            key.erase(std::remove(key.begin(), key.end(), '"'), key.end());
            key.erase(std::remove(key.begin(), key.end(), ' '), key.end());
            
            value.erase(std::remove(value.begin(), value.end(), '"'), value.end());
            value.erase(0, value.find_first_not_of(" "));
            value.erase(value.find_last_not_of(" ") + 1);
            
            if (key == "id") {
                id = std::stoi(value);
            } else if (key == "name") {
                name = value;
            } else if (key == "email") {
                email = value;
            }
        }
        
        if (id > 0 && !name.empty() && !email.empty()) {
            auto user = std::make_shared<User>(id, name, email);
            return user;
        }
        
        return nullptr;
        
    } catch (const std::exception&) {
        return nullptr; // Linha inválida, ignora
    }
}

// Método auxiliar para salvar todos os usuários
void FileUserRepository::saveAll(const std::vector<std::shared_ptr<User>>& users) {
    std::ofstream file(filePath);
    if (!file.good()) {
        throw Agenda::PersistenceException("Cannot write to users file: " + filePath);
    }
    
    file << "[\n";
    for (size_t i = 0; i < users.size(); ++i) {
        const auto& user = users[i];
        file << "  {\"id\":" << user->getId() 
             << ",\"name\":\"" << user->getName() 
             << "\",\"email\":\"" << user->getEmail() << "\"}";
        
        if (i < users.size() - 1) {
            file << ",";
        }
        file << "\n";
    }
    file << "]\n";
    
    file.close();
}