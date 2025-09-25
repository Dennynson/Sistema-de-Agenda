#ifndef AGENDA_INTERFACES_ICALENDAR_SERVICE_H
#define AGENDA_INTERFACES_ICALENDAR_SERVICE_H

#include <memory>
#include <vector>

// Forward declarations
class Event;

/**
 * @brief Interface para serviços de calendário
 */
class ICalendarService {
public:
    virtual ~ICalendarService() = default;

    // Operações básicas do calendário
    virtual std::vector<std::unique_ptr<Event>> getAllEvents() const = 0;
    virtual std::unique_ptr<Event> createEvent(const std::string& title) = 0;
    virtual bool deleteEvent(int eventId) = 0;
};

#endif // ICALENDAR_SERVICE_H