#ifndef AGENDA_INTERFACES_ICATEGORY_REPOSITORY_H
#define AGENDA_INTERFACES_ICATEGORY_REPOSITORY_H

#include <memory>
#include <vector>

// Forward declaration
class Category;

/**
 * @brief Interface para repositório de categorias
 */
class ICategoryRepository {
public:
    virtual ~ICategoryRepository() = default;

    // Operações CRUD básicas
    virtual int save(const Category& category) = 0;
    virtual std::shared_ptr<Category> findById(int categoryId) const = 0;
    virtual std::vector<std::shared_ptr<Category>> findAll() const = 0;
    virtual bool remove(int categoryId) = 0;
};

#endif // ICATEGORY_REPOSITORY_H