#include "domain/Recurrence.h"
#include "exceptions/AgendaExceptions.h"
#include <ctime>
#include <cstring>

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
    // Precisão: avançar 'interval' meses preservando o dia do mês, quando
    // possível. Se o próximo mês não possuir o mesmo dia (ex: 31 -> fevereiro),
    // usamos o último dia do mês seguinte.
    // Convertendo para time_t / tm para manipular mês e dia com calendário.
    std::time_t tt = system_clock::to_time_t(currentDate);
    std::tm tm{};

    // Helper portátil usando std::localtime (cópia do tm retornado)
    auto localtime_safe_func = [](const std::time_t* timep, std::tm* out) {
        if (!timep || !out) return;
        std::tm* p = std::localtime(timep);
        if (p) {
            std::memcpy(out, p, sizeof(std::tm));
        } else {
            std::memset(out, 0, sizeof(std::tm));
        }
    };

    localtime_safe_func(&tt, &tm);

    int orig_day = tm.tm_mday;
    int orig_month = tm.tm_mon; // 0-11
    int orig_year = tm.tm_year; // years since 1900

    // Avança 'interval' meses
    int new_month_index = orig_month + interval;
    int year_delta = new_month_index / 12;
    int target_month = new_month_index % 12;
    if (target_month < 0) { // defensive, though interval >0 ensured by ctor
        target_month += 12;
        year_delta -= 1;
    }
    int target_year = orig_year + year_delta;

    // Monta tm para o primeiro dia do mês alvo (hora preservada)
    std::tm tm_target{};
    tm_target.tm_year = target_year;
    tm_target.tm_mon = target_month;
    tm_target.tm_mday = 1;
    tm_target.tm_hour = tm.tm_hour;
    tm_target.tm_min = tm.tm_min;
    tm_target.tm_sec = tm.tm_sec;
    // Forçar recalculo de DST pelo mktime
    tm_target.tm_isdst = -1;

    // Preparar tm para mês seguinte
    std::tm tm_next_month = tm_target;
    tm_next_month.tm_mon += 1;
    tm_next_month.tm_isdst = -1;

    // Obter time_t do primeiro dia do mês seguinte e subtrair 24h para obter o último dia
    std::time_t t_next = std::mktime(&tm_next_month);
    system_clock::time_point tp_next_month = system_clock::from_time_t(t_next);
    system_clock::time_point last_day_tp = tp_next_month - hours(24);
    std::time_t tt_last = system_clock::to_time_t(last_day_tp);
    std::tm tm_last{};
    localtime_safe_func(&tt_last, &tm_last);

    int last_day = tm_last.tm_mday;

    // Decide dia alvo: min(orig_day, last_day)
    int chosen_day = std::min(orig_day, last_day);

    // Monta tm com dia escolhido
    std::tm tm_result{};
    tm_result.tm_year = target_year;
    tm_result.tm_mon = target_month;
    tm_result.tm_mday = chosen_day;
    tm_result.tm_hour = tm.tm_hour;
    tm_result.tm_min = tm.tm_min;
    tm_result.tm_sec = tm.tm_sec;
    tm_result.tm_isdst = -1; // permite mktime recalcular DST corretamente

    std::time_t tt_result = std::mktime(&tm_result);
    return system_clock::from_time_t(tt_result);
}

std::unique_ptr<Recurrence> MonthlyRecurrence::clone() const {
    return std::make_unique<MonthlyRecurrence>(interval);
}