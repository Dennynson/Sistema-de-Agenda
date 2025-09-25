#ifndef AGENDA_PERSISTENCE_FILE_USER_REPOSITORY_H
#define AGENDA_PERSISTENCE_FILE_USER_REPOSITORY_H

#include "interfaces/IUserRepository.h"
#include <string>

// Forward declaration
class User;

/**
 * @brief Implementação de IUserRepository baseada em arquivos
 */
class FileUserRepository : public IUserRepository {
private:
    std::string filePath;

public:
    explicit FileUserRepository(const std::string& filePath);

    // Implementação da interface IUserRepository
    int save(const User& user) override;
    std::shared_ptr<User> findById(int userId) const override;
    std::shared_ptr<User> findByEmail(const std::string& email) const override;
    std::vector<std::shared_ptr<User>> findAll() const override;
    bool remove(int userId) override;
};

#endif // AGENDA_PERSISTENCE_FILE_USER_REPOSITORY_H