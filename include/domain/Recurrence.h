#ifndef AGENDA_DOMAIN_RECURRENCE_H
#define AGENDA_DOMAIN_RECURRENCE_H

#include <chrono>
#include <memory>

/**
 * @brief Tipos de recorrência
 */
enum class RecurrenceType {
    DAILY,
    WEEKLY,
    MONTHLY
};

/**
 * @brief Classe abstrata para recorrência (Strategy Pattern)
 */
class Recurrence {
protected:
    RecurrenceType type;
    int interval;

public:
    explicit Recurrence(RecurrenceType type, int interval = 1);
    virtual ~Recurrence() = default;

    // Método virtual puro - polimorfismo
    virtual std::chrono::system_clock::time_point getNextOccurrence(
        const std::chrono::system_clock::time_point& currentDate) const = 0;

    RecurrenceType getType() const;
    int getInterval() const;
};

/**
 * @brief Recorrência diária - herança
 */
class DailyRecurrence : public Recurrence {
public:
    explicit DailyRecurrence(int interval = 1);
    
    std::chrono::system_clock::time_point getNextOccurrence(
        const std::chrono::system_clock::time_point& currentDate) const override;
};

/**
 * @brief Recorrência semanal - herança
 */
class WeeklyRecurrence : public Recurrence {
public:
    explicit WeeklyRecurrence(int interval = 1);
    
    std::chrono::system_clock::time_point getNextOccurrence(
        const std::chrono::system_clock::time_point& currentDate) const override;
};

#endif // AGENDA_DOMAIN_RECURRENCE_H