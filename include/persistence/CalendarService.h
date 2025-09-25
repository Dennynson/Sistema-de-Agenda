#ifndef AGENDA_PERSISTENCE_CALENDAR_SERVICE_H
#define AGENDA_PERSISTENCE_CALENDAR_SERVICE_H

#include <memory>
#include "../interfaces/ICalendarService.h"
#include "../interfaces/IEventRepository.h"
#include "../interfaces/ICategoryRepository.h"
#include "../interfaces/IUserRepository.h"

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
};

#endif // CALENDAR_SERVICE_H