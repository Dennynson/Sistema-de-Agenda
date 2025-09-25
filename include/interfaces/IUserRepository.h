#ifndef AGENDA_INTERFACES_IUSER_REPOSITORY_H
#define AGENDA_INTERFACES_IUSER_REPOSITORY_H

#include <memory>
#include <vector>

// Forward declaration
class User;

/**
 * @brief Interface para repositório de usuários (Repository Pattern)
 */
class IUserRepository {
public:
    virtual ~IUserRepository() = default;

    // Operações CRUD básicas
    virtual int save(const User& user) = 0;
    virtual std::shared_ptr<User> findById(int userId) const = 0;
    virtual std::shared_ptr<User> findByEmail(const std::string& email) const = 0;
    virtual std::vector<std::shared_ptr<User>> findAll() const = 0;
    virtual bool remove(int userId) = 0;
};

#endif // AGENDA_INTERFACES_IUSER_REPOSITORY_H