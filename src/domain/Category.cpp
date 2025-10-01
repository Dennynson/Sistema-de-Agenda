#include "domain/Category.h"
#include "exceptions/AgendaExceptions.h"
#include <regex>

static int nextCategoryId = 1;

Category::Category(const std::string& name, const std::string& color) 
    : id(nextCategoryId++), name(name), color(color), parentCategory(nullptr) {
    
    // Validação do nome
    if (name.empty() || name.length() > 50) {
        throw Agenda::InvalidDataException("category name", "Name cannot be empty or longer than 50 characters");
    }
    
    // Validação básica da cor (formato hex)
    std::regex colorPattern(R"(^#[0-9A-Fa-f]{6}$)");
    if (!std::regex_match(color, colorPattern)) {
        throw Agenda::InvalidDataException("color", "Color must be in hex format (#RRGGBB)");
    }
}

// Construtor para carregar dados salvos (com ID específico)
Category::Category(int id, const std::string& name, const std::string& color) 
    : id(id), name(name), color(color), parentCategory(nullptr) {
    
    // Atualizar contador se necessário para evitar conflitos
    if (id >= nextCategoryId) {
        nextCategoryId = id + 1;
    }
    
    // Validação do nome
    if (name.empty() || name.length() > 50) {
        throw Agenda::InvalidDataException("category name", "Name cannot be empty or longer than 50 characters");
    }
    
    // Validação básica da cor (formato hex)
    std::regex colorPattern(R"(^#[0-9A-Fa-f]{6}$)");
    if (!std::regex_match(color, colorPattern)) {
        throw Agenda::InvalidDataException("color", "Color must be in hex format (#RRGGBB)");
    }
}

int Category::getId() const {
    return id;
}

const std::string& Category::getName() const {
    return name;
}

const std::string& Category::getColor() const {
    return color;
}

std::shared_ptr<Category> Category::getParentCategory() const {
    return parentCategory;
}

void Category::setParentCategory(std::shared_ptr<Category> parent) {
    // Evitar referência circular
    if (parent && parent->getId() == this->id) {
        throw Agenda::InvalidDataException("parent category", "Category cannot be parent of itself");
    }
    
    // Verificar se não cria ciclo (parent -> grandparent -> ... -> this)
    auto currentParent = parent;
    while (currentParent) {
        if (currentParent->getId() == this->id) {
            throw Agenda::InvalidDataException("parent category", "Circular reference detected");
        }
        currentParent = currentParent->getParentCategory();
    }
    
    this->parentCategory = parent;
}

void Category::setColor(const std::string& newColor) {
    std::regex colorPattern(R"(^#[0-9A-Fa-f]{6}$)");
    if (!std::regex_match(newColor, colorPattern)) {
        throw Agenda::InvalidDataException("color", "Color must be in hex format (#RRGGBB)");
    }
    this->color = newColor;
}

bool Category::isSubcategoryOf(const Category& other) const {
    auto current = parentCategory;
    while (current) {
        if (current->getId() == other.getId()) {
            return true;
        }
        current = current->getParentCategory();
    }
    return false;
}

std::string Category::getFullPath() const {
    if (!parentCategory) {
        return name;
    }
    return parentCategory->getFullPath() + " > " + name;
}

std::string Category::toString() const {
    std::string parentInfo = parentCategory ? 
        " (Parent: " + parentCategory->getName() + ")" : "";
    
    return "Category{ID: " + std::to_string(id) + 
           ", Name: '" + name + 
           "', Color: " + color + 
           parentInfo + "}";
}