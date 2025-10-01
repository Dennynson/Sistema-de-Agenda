#include "domain/Recurrence.h"
#include "exceptions/AgendaExceptions.h"

// Implementação da classe base Recurrence
Recurrence::Recurrence(RecurrenceType type, int interval) 
    : type(type), interval(interval) {
    if (interval <= 0) {
        throw Agenda::InvalidDataException("interval", "Interval must be positive");
    }
}

RecurrenceType Recurrence::getType() const {
    return type;
}

int Recurrence::getInterval() const {
    return interval;
}

std::string Recurrence::toString() const {
    std::string typeStr;
    switch (type) {
        case RecurrenceType::DAILY: typeStr = "Diária"; break;
        case RecurrenceType::WEEKLY: typeStr = "Semanal"; break;
        case RecurrenceType::MONTHLY: typeStr = "Mensal"; break;
    }
    return typeStr + " (a cada " + std::to_string(interval) + 
           (interval == 1 ? (type == RecurrenceType::DAILY ? " dia)" : 
                            type == RecurrenceType::WEEKLY ? " semana)" : " mês)") :
                           (type == RecurrenceType::DAILY ? " dias)" : 
                            type == RecurrenceType::WEEKLY ? " semanas)" : " meses)"));
}

// Implementação DailyRecurrence
DailyRecurrence::DailyRecurrence(int interval) 
    : Recurrence(RecurrenceType::DAILY, interval) {}

std::chrono::system_clock::time_point DailyRecurrence::getNextOccurrence(
    const std::chrono::system_clock::time_point& currentDate) const {
    
    using namespace std::chrono;
    return currentDate + hours(24 * interval);
}

std::unique_ptr<Recurrence> DailyRecurrence::clone() const {
    return std::make_unique<DailyRecurrence>(interval);
}

// Implementação WeeklyRecurrence
WeeklyRecurrence::WeeklyRecurrence(int interval) 
    : Recurrence(RecurrenceType::WEEKLY, interval) {}

std::chrono::system_clock::time_point WeeklyRecurrence::getNextOccurrence(
    const std::chrono::system_clock::time_point& currentDate) const {
    
    using namespace std::chrono;
    return currentDate + hours(24 * 7 * interval);
}

std::unique_ptr<Recurrence> WeeklyRecurrence::clone() const {
    return std::make_unique<WeeklyRecurrence>(interval);
}

// Implementação MonthlyRecurrence
MonthlyRecurrence::MonthlyRecurrence(int interval) 
    : Recurrence(RecurrenceType::MONTHLY, interval) {}

std::chrono::system_clock::time_point MonthlyRecurrence::getNextOccurrence(
    const std::chrono::system_clock::time_point& currentDate) const {
    
    using namespace std::chrono;
    
    // Aproximação: 30 dias por mês
    // Em implementação real, seria mais preciso considerando calendário
    return currentDate + hours(24 * 30 * interval);
}

std::unique_ptr<Recurrence> MonthlyRecurrence::clone() const {
    return std::make_unique<MonthlyRecurrence>(interval);
}