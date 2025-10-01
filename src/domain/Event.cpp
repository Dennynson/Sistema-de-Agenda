#include "domain/Event.h"
#include "domain/Category.h"
#include "domain/Recurrence.h"
#include "domain/User.h"
#include "exceptions/AgendaExceptions.h"
#include <algorithm>

static int nextEventId = 1;

Event::Event(const std::string& title, 
             const std::chrono::system_clock::time_point& startDateTime,
             const std::chrono::system_clock::time_point& endDateTime,
             std::shared_ptr<User> owner)
    : id(nextEventId++), title(title), startDateTime(startDateTime), 
      endDateTime(endDateTime), owner(owner) {
    
    // Validação do título
    if (title.empty() || title.length() > 200) {
        throw Agenda::InvalidDataException("title", "Title cannot be empty or longer than 200 characters");
    }
    
    // Validação das datas
    if (endDateTime <= startDateTime) {
        throw Agenda::InvalidDataException("end date", "End date must be after start date");
    }
    
    // Validação do proprietário
    if (!owner) {
        throw Agenda::InvalidDataException("owner", "Event must have an owner");
    }
    
    // Adicionar owner como participante inicial
    participants.push_back(owner);
}

// Construtor para carregar dados salvos (com ID específico)
Event::Event(int id, const std::string& title, 
             const std::chrono::system_clock::time_point& startDateTime,
             const std::chrono::system_clock::time_point& endDateTime,
             std::shared_ptr<User> owner)
    : id(id), title(title), startDateTime(startDateTime), 
      endDateTime(endDateTime), owner(owner) {
    
    // Atualizar contador se necessário para evitar conflitos
    if (id >= nextEventId) {
        nextEventId = id + 1;
    }
    
    // Validação do título
    if (title.empty() || title.length() > 200) {
        throw Agenda::InvalidDataException("title", "Title cannot be empty or longer than 200 characters");
    }
    
    // Validação das datas
    if (endDateTime <= startDateTime) {
        throw Agenda::InvalidDataException("end date", "End date must be after start date");
    }
    
    // Validação do proprietário
    if (!owner) {
        throw Agenda::InvalidDataException("owner", "Event must have an owner");
    }
    
    // Adicionar owner como participante inicial
    participants.push_back(owner);
}

int Event::getId() const {
    return id;
}

const std::string& Event::getTitle() const {
    return title;
}

void Event::setTitle(const std::string& newTitle) {
    if (newTitle.empty() || newTitle.length() > 200) {
        throw Agenda::InvalidDataException("title", "Title cannot be empty or longer than 200 characters");
    }
    this->title = newTitle;
}

const std::string& Event::getDescription() const {
    return description;
}

void Event::setDescription(const std::string& newDescription) {
    if (newDescription.length() > 1000) {
        throw Agenda::InvalidDataException("description", "Description cannot be longer than 1000 characters");
    }
    this->description = newDescription;
}

std::chrono::system_clock::time_point Event::getStartDateTime() const {
    return startDateTime;
}

std::chrono::system_clock::time_point Event::getEndDateTime() const {
    return endDateTime;
}

void Event::setDateTimeRange(const std::chrono::system_clock::time_point& start,
                            const std::chrono::system_clock::time_point& end) {
    if (end <= start) {
        throw Agenda::InvalidDataException("end date", "End date must be after start date");
    }
    this->startDateTime = start;
    this->endDateTime = end;
}

void Event::setDuration(int minutes) {
    if (minutes <= 0) {
        throw Agenda::InvalidDataException("duration", "Duration must be greater than zero");
    }
    this->endDateTime = this->startDateTime + std::chrono::minutes(minutes);
}

std::shared_ptr<Category> Event::getCategory() const {
    return category;
}

void Event::setCategory(std::shared_ptr<Category> newCategory) {
    this->category = newCategory;
}

std::shared_ptr<User> Event::getOwner() const {
    return owner;
}

void Event::setOwner(std::shared_ptr<User> newOwner) {
    if (!newOwner) {
        throw Agenda::InvalidDataException("owner", "Event must have an owner");
    }
    this->owner = newOwner;
}

void Event::setRecurrence(std::unique_ptr<Recurrence> newRecurrence) {
    this->recurrence = std::move(newRecurrence);
}

const Recurrence* Event::getRecurrence() const {
    return recurrence.get();
}

bool Event::hasRecurrence() const {
    return recurrence != nullptr;
}

std::chrono::system_clock::time_point Event::getNextOccurrence() const {
    if (!recurrence) {
        return std::chrono::system_clock::time_point{}; // Evento único
    }
    return recurrence->getNextOccurrence(startDateTime);
}

std::chrono::minutes Event::getDuration() const {
    return std::chrono::duration_cast<std::chrono::minutes>(endDateTime - startDateTime);
}

bool Event::isOnDate(const std::chrono::system_clock::time_point& date) const {
    using namespace std::chrono;
    
    // Converter para time_t para comparação de datas
    auto eventDay = system_clock::to_time_t(startDateTime);
    auto queryDay = system_clock::to_time_t(date);
    
    // Comparar apenas as datas (ignorar horário)
    auto eventTm = *std::localtime(&eventDay);
    auto queryTm = *std::localtime(&queryDay);
    
    return (eventTm.tm_year == queryTm.tm_year &&
            eventTm.tm_mon == queryTm.tm_mon &&
            eventTm.tm_mday == queryTm.tm_mday);
}

std::string Event::toString() const {
    using namespace std::chrono;
    
    auto startTime = system_clock::to_time_t(startDateTime);
    auto endTime = system_clock::to_time_t(endDateTime);
    
    std::string result = "Event{ID: " + std::to_string(id) + 
                        ", Title: '" + title + "'";
    
    if (!description.empty()) {
        result += ", Description: '" + description + "'";
    }
    
    // Formatação básica de data/hora (seria melhor com <format> em C++20)
    result += ", Start: " + std::string(std::ctime(&startTime));
    result = result.substr(0, result.length() - 1); // Remove \n do ctime
    
    result += ", End: " + std::string(std::ctime(&endTime));
    result = result.substr(0, result.length() - 1); // Remove \n do ctime
    
    if (category) {
        result += ", Category: " + category->getName();
    }
    
    if (owner) {
        result += ", Owner: " + owner->getName();
    }
    
    if (recurrence) {
        result += ", Recurrence: " + recurrence->toString();
    }
    
    result += "}";
    return result;
}

// ===== MÉTODOS DE PARTICIPANTES =====

const std::vector<std::shared_ptr<User>>& Event::getParticipants() const {
    return participants;
}

int Event::getParticipantCount() const {
    return static_cast<int>(participants.size());
}

bool Event::hasParticipant(int userId) const {
    for (const auto& participant : participants) {
        if (participant && participant->getId() == userId) {
            return true;
        }
    }
    return false;
}

void Event::addParticipant(std::shared_ptr<User> user) {
    if (!user) {
        throw Agenda::InvalidDataException("user", "Cannot add null user as participant");
    }
    
    // Verificar se já é participante
    if (hasParticipant(user->getId())) {
        return; // Já é participante, não adicionar duplicado
    }
    
    participants.push_back(user);
}

void Event::removeParticipant(int userId) {
    // Não permitir remover o owner
    if (owner && owner->getId() == userId) {
        throw Agenda::InvalidDataException("participant", "Cannot remove event owner from participants");
    }
    
    participants.erase(
        std::remove_if(participants.begin(), participants.end(),
            [userId](const std::shared_ptr<User>& user) {
                return user && user->getId() == userId;
            }),
        participants.end()
    );
}

void Event::clearParticipants() {
    participants.clear();
    // Re-adicionar owner
    if (owner) {
        participants.push_back(owner);
    }
}

// Implementação dos operadores de comparação
bool Event::operator==(const Event& other) const {
    // Dois eventos são iguais se têm o mesmo ID
    return this->id == other.id;
}

bool Event::operator!=(const Event& other) const {
    return !(*this == other);
}

bool Event::operator<(const Event& other) const {
    // Evento é "menor" se acontece antes (data/hora de início)
    return this->startDateTime < other.startDateTime;
}

bool Event::operator>(const Event& other) const {
    return other < *this;
}

bool Event::operator<=(const Event& other) const {
    return !(*this > other);
}

bool Event::operator>=(const Event& other) const {
    return !(*this < other);
}