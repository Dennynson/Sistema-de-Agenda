#ifndef AGENDA_PERSISTENCE_FILE_EVENT_REPOSITORY_H
#define AGENDA_PERSISTENCE_FILE_EVENT_REPOSITORY_H

#include <string>
#include "../interfaces/IEventRepository.h"

/**
 * @brief Implementação de repositório de eventos baseada em arquivo
 */
class FileEventRepository : public IEventRepository {
private:
    std::string filePath;

public:
    explicit FileEventRepository(const std::string& filePath);

    // Implementação da interface
    int save(const Event& event) override;
    std::unique_ptr<Event> findById(int eventId) const override;
    std::vector<std::unique_ptr<Event>> findAll() const override;
    bool remove(int eventId) override;
};

#endif // FILE_EVENT_REPOSITORY_H