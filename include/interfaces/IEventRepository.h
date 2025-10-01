#ifndef AGENDA_INTERFACES_IEVENT_REPOSITORY_H
#define AGENDA_INTERFACES_IEVENT_REPOSITORY_H

#include <memory>
#include <vector>
#include <chrono>

// Forward declaration
class Event;

/**
 * @brief Interface para repositório de eventos (Repository Pattern)
 */
class IEventRepository {
public:
    virtual ~IEventRepository() = default;

    // Operações CRUD básicas
    virtual int save(const Event& event) = 0;
    virtual std::unique_ptr<Event> findById(int eventId) const = 0;
    virtual std::vector<std::unique_ptr<Event>> findAll() const = 0;
    virtual bool remove(int eventId) = 0;
    
    // Métodos de busca específicos
    virtual std::vector<std::unique_ptr<Event>> findByDate(const std::chrono::system_clock::time_point& date) const = 0;
    virtual std::vector<std::unique_ptr<Event>> findByUser(int userId) const = 0;
    virtual std::vector<std::unique_ptr<Event>> findByCategory(int categoryId) const = 0;
};

#endif // IEVENT_REPOSITORY_H