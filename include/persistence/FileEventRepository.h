#ifndef AGENDA_PERSISTENCE_FILE_EVENT_REPOSITORY_H
#define AGENDA_PERSISTENCE_FILE_EVENT_REPOSITORY_H

#include <string>
#include <chrono>
#include <memory>
#include "../interfaces/IEventRepository.h"
#include "../interfaces/IUserRepository.h"
#include "../interfaces/ICategoryRepository.h"

/**
 * @brief Implementação de repositório de eventos baseada em arquivo
 */
class FileEventRepository : public IEventRepository {
private:
    std::string filePath;
    std::shared_ptr<IUserRepository> userRepository;
    std::shared_ptr<ICategoryRepository> categoryRepository;

public:
    explicit FileEventRepository(const std::string& filePath, 
                                std::shared_ptr<IUserRepository> userRepo,
                                std::shared_ptr<ICategoryRepository> categoryRepo);

    // Implementação da interface
    int save(const Event& event) override;
    std::unique_ptr<Event> findById(int eventId) const override;
    std::vector<std::unique_ptr<Event>> findAll() const override;
    bool remove(int eventId) override;
    
    // Métodos de busca específicos
    std::vector<std::unique_ptr<Event>> findByDate(const std::chrono::system_clock::time_point& date) const override;
    std::vector<std::unique_ptr<Event>> findByUser(int userId) const override;
    std::vector<std::unique_ptr<Event>> findByCategory(int categoryId) const override;

private:
    // Métodos auxiliares
    std::string timePointToString(const std::chrono::system_clock::time_point& tp) const;
    std::chrono::system_clock::time_point stringToTimePoint(const std::string& str) const;
    std::unique_ptr<Event> parseEventFromJson(const std::string& jsonLine) const;
    void saveAll(const std::vector<std::unique_ptr<Event>>& events);
};

#endif // FILE_EVENT_REPOSITORY_H