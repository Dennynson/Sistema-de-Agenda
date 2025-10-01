#ifndef AGENDA_PERSISTENCE_CALENDAR_SERVICE_H
#define AGENDA_PERSISTENCE_CALENDAR_SERVICE_H

#include <memory>
#include <chrono>
#include <sstream>
#include "../interfaces/ICalendarService.h"
#include "../interfaces/IEventRepository.h"
#include "../interfaces/ICategoryRepository.h"
#include "../interfaces/IUserRepository.h"
#include "../domain/Recurrence.h"

// Forward declarations
class User;
class Category;

/**
 * @brief Serviço de calendário que coordena operações entre repositórios
 */
class CalendarService : public ICalendarService {
private:
    std::shared_ptr<IEventRepository> eventRepository;
    std::shared_ptr<ICategoryRepository> categoryRepository;
    std::shared_ptr<IUserRepository> userRepository;

public:
    CalendarService(std::shared_ptr<IEventRepository> eventRepository,
                   std::shared_ptr<ICategoryRepository> categoryRepository,
                   std::shared_ptr<IUserRepository> userRepository);

    // Implementação da interface
    std::vector<std::unique_ptr<Event>> getAllEvents() const override;
    std::unique_ptr<Event> createEvent(const std::string& title) override;
    bool deleteEvent(int eventId) override;
    
    // Métodos adicionais de alto nível
    int createUser(const std::string& name, const std::string& email);
    int createCategory(const std::string& name, const std::string& color = "#3498db");
    int createEventDetailed(const std::string& title,
                           const std::string& description,
                           const std::chrono::system_clock::time_point& startTime,
                           const std::chrono::system_clock::time_point& endTime,
                           int userId,
                           int categoryId = 0);
    
    // Consultas especializadas
    std::vector<std::unique_ptr<Event>> getEventsForDate(const std::chrono::system_clock::time_point& date) const;
    std::vector<std::unique_ptr<Event>> getEventsForUser(int userId) const;
    std::vector<std::unique_ptr<Event>> getEventsForCategory(int categoryId) const;
    std::vector<std::shared_ptr<User>> getAllUsers() const;
    std::vector<std::shared_ptr<Category>> getAllCategories() const;
    
    // Operações de remoção
    bool deleteUser(int userId);
    bool deleteCategory(int categoryId);
    
    // Operações de atualização
    bool updateEvent(const Event& event);
    
    // Funcionalidades avançadas
    bool addRecurrenceToEvent(int eventId, RecurrenceType type, int interval = 1);
    std::string getSystemStats() const;
};

#endif // CALENDAR_SERVICE_H