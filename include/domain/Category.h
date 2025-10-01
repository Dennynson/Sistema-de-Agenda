#ifndef AGENDA_DOMAIN_CATEGORY_H
#define AGENDA_DOMAIN_CATEGORY_H

#include <string>
#include <memory>

/**
 * @brief Representa uma categoria para classificação de eventos
 */
class Category {
private:
    int id;
    std::string name;
    std::string color;
    std::shared_ptr<Category> parentCategory;  // Hierarquia

public:
    // Construtor básico
    explicit Category(const std::string& name, const std::string& color = "#3498db");

    // Construtor para carregar dados salvos (com ID específico)
    Category(int id, const std::string& name, const std::string& color = "#3498db");

    // Getters essenciais
    int getId() const;
    const std::string& getName() const;
    const std::string& getColor() const;
    std::shared_ptr<Category> getParentCategory() const;

    // Setter para hierarquia
    void setParentCategory(std::shared_ptr<Category> parent);

    // Métodos adicionais
    void setColor(const std::string& newColor);
    bool isSubcategoryOf(const Category& other) const;
    std::string getFullPath() const;
    std::string toString() const;

    // Operador de comparação
    bool operator==(const Category& other) const;
};

#endif // AGENDA_DOMAIN_CATEGORY_H