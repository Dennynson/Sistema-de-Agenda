#include "persistence/FileCategoryRepository.h"
#include "domain/Category.h"
#include "exceptions/AgendaExceptions.h"
#include <fstream>
#include <sstream>
#include <algorithm>

FileCategoryRepository::FileCategoryRepository(const std::string& filePath) 
    : filePath(filePath) {
    // Criar arquivo se não existir
    std::ifstream file(filePath);
    if (!file.good()) {
        std::ofstream newFile(filePath);
        if (!newFile.good()) {
            throw Agenda::PersistenceException("Cannot create categories file: " + filePath);
        }
        newFile << "[]"; // JSON array vazio
        newFile.close();
    }
}

int FileCategoryRepository::save(const Category& category) {
    try {
        auto categories = findAll();
        
        // Verificar se nome já existe (no mesmo nível hierárquico)
        for (const auto& existing : categories) {
            if (existing->getName() == category.getName() && 
                existing->getId() != category.getId()) {
                
                // Verificar se estão no mesmo nível (mesmo parent)
                auto existingParent = existing->getParentCategory();
                auto categoryParent = category.getParentCategory();
                
                bool sameLevel = (!existingParent && !categoryParent) ||
                               (existingParent && categoryParent && 
                                existingParent->getId() == categoryParent->getId());
                
                if (sameLevel) {
                    throw Agenda::InvalidDataException("category name", 
                        "Category name already exists at this level");
                }
            }
        }
        
        // Verificar se é update ou insert
        bool isUpdate = false;
        for (auto& existing : categories) {
            if (existing->getId() == category.getId()) {
                // Update: substituir categoria existente
                *existing = category;
                isUpdate = true;
                break;
            }
        }
        
        if (!isUpdate) {
            // Insert: adicionar nova categoria
            categories.push_back(std::make_shared<Category>(category));
        }
        
        saveAll(categories);
        return category.getId();
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to save category: " + std::string(e.what()));
    }
}

std::shared_ptr<Category> FileCategoryRepository::findById(int categoryId) const {
    try {
        auto categories = findAll();
        auto it = std::find_if(categories.begin(), categories.end(),
            [categoryId](const std::shared_ptr<Category>& cat) {
                return cat->getId() == categoryId;
            });
        
        return (it != categories.end()) ? *it : nullptr;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to find category by ID: " + std::string(e.what()));
    }
}

std::shared_ptr<Category> FileCategoryRepository::findByName(const std::string& name) const {
    try {
        auto categories = findAll();
        auto it = std::find_if(categories.begin(), categories.end(),
            [&name](const std::shared_ptr<Category>& cat) {
                return cat->getName() == name;
            });
        
        return (it != categories.end()) ? *it : nullptr;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to find category by name: " + std::string(e.what()));
    }
}

std::vector<std::shared_ptr<Category>> FileCategoryRepository::findAll() const {
    try {
        std::vector<std::shared_ptr<Category>> categories;
        std::vector<std::shared_ptr<Category>> tempCategories;
        
        std::ifstream file(filePath);
        if (!file.good()) {
            return categories; // Arquivo não existe, retorna lista vazia
        }
        
        // Primeira passagem: criar todas as categorias sem hierarquia
        std::string line;
        while (std::getline(file, line)) {
            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);
            
            if (line.empty() || line == "[" || line == "]") continue;
            
            // Remover vírgula no final se existir
            if (line.back() == ',') {
                line.pop_back();
            }
            
            auto category = parseCategoryFromJson(line);
            if (category) {
                tempCategories.push_back(category);
            }
        }
        
        // Segunda passagem: estabelecer hierarquia (simplificado)
        return tempCategories;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to load categories: " + std::string(e.what()));
    }
}

std::vector<std::shared_ptr<Category>> FileCategoryRepository::findByParent(int parentId) const {
    try {
        auto allCategories = findAll();
        std::vector<std::shared_ptr<Category>> children;
        
        for (const auto& cat : allCategories) {
            auto parent = cat->getParentCategory();
            if (parent && parent->getId() == parentId) {
                children.push_back(cat);
            }
        }
        
        return children;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to find categories by parent: " + std::string(e.what()));
    }
}

bool FileCategoryRepository::remove(int categoryId) {
    try {
        auto categories = findAll();
        auto originalSize = categories.size();
        
        // Verificar se há subcategorias
        for (const auto& cat : categories) {
            auto parent = cat->getParentCategory();
            if (parent && parent->getId() == categoryId) {
                throw Agenda::InvalidDataException("category", 
                    "Cannot remove category that has subcategories");
            }
        }
        
        categories.erase(std::remove_if(categories.begin(), categories.end(),
            [categoryId](const std::shared_ptr<Category>& cat) {
                return cat->getId() == categoryId;
            }), categories.end());
        
        if (categories.size() < originalSize) {
            saveAll(categories);
            return true;
        }
        
        return false;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to remove category: " + std::string(e.what()));
    }
}

// Método auxiliar para parsing JSON simples
std::shared_ptr<Category> FileCategoryRepository::parseCategoryFromJson(const std::string& jsonLine) const {
    try {
        // Parse JSON simples: {"id":1,"name":"Trabalho","color":"#FF5733","parentId":null}
        std::string line = jsonLine;
        
        if (line.front() == '{') line = line.substr(1);
        if (line.back() == '}') line.pop_back();
        
        int id = 0;
        std::string name, color = "#3498db";
        int parentId = -1;
        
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
            } else if (key == "color") {
                color = value;
            } else if (key == "parentId" && value != "null") {
                parentId = std::stoi(value);
            }
        }
        
        if (id > 0 && !name.empty()) {
            auto category = std::make_shared<Category>(id, name, color);
            return category;
        }
        
        return nullptr;
        
    } catch (const std::exception&) {
        return nullptr; // Linha inválida, ignora
    }
}

// Método auxiliar para salvar todas as categorias
void FileCategoryRepository::saveAll(const std::vector<std::shared_ptr<Category>>& categories) {
    std::ofstream file(filePath);
    if (!file.good()) {
        throw Agenda::PersistenceException("Cannot write to categories file: " + filePath);
    }
    
    file << "[\n";
    for (size_t i = 0; i < categories.size(); ++i) {
        const auto& cat = categories[i];
        file << "  {\"id\":" << cat->getId() 
             << ",\"name\":\"" << cat->getName() 
             << "\",\"color\":\"" << cat->getColor() << "\"";
        
        auto parent = cat->getParentCategory();
        if (parent) {
            file << ",\"parentId\":" << parent->getId();
        } else {
            file << ",\"parentId\":null";
        }
        
        file << "}";
        
        if (i < categories.size() - 1) {
            file << ",";
        }
        file << "\n";
    }
    file << "]\n";
    
    file.close();
}