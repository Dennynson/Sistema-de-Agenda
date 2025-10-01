#ifndef AGENDA_PERSISTENCE_FILE_CATEGORY_REPOSITORY_H
#define AGENDA_PERSISTENCE_FILE_CATEGORY_REPOSITORY_H

#include <string>
#include "../interfaces/ICategoryRepository.h"

/**
 * @brief Implementação de repositório de categorias baseada em arquivo
 */
class FileCategoryRepository : public ICategoryRepository {
private:
    std::string filePath;

public:
    explicit FileCategoryRepository(const std::string& filePath);

    // Implementação da interface
    int save(const Category& category) override;
    std::shared_ptr<Category> findById(int categoryId) const override;
    std::vector<std::shared_ptr<Category>> findAll() const override;
    bool remove(int categoryId) override;
    
    // Métodos específicos implementados
    std::shared_ptr<Category> findByName(const std::string& name) const;
    std::vector<std::shared_ptr<Category>> findByParent(int parentId) const;

private:
    // Métodos auxiliares
    std::shared_ptr<Category> parseCategoryFromJson(const std::string& jsonLine) const;
    void saveAll(const std::vector<std::shared_ptr<Category>>& categories);
};

#endif // FILE_CATEGORY_REPOSITORY_H