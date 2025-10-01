#ifndef AGENDA_DOMAIN_EVENT_H
#define AGENDA_DOMAIN_EVENT_H

#include <string>
#include <chrono>
#include <memory>
#include <vector>

// Forward declarations
class Category;
class Recurrence;
class User;

/**
 * @brief Representa um evento na agenda
 */
class Event {
private:
    int id;
    std::string title;
    std::string description;
    std::chrono::system_clock::time_point startDateTime;
    std::chrono::system_clock::time_point endDateTime;
    std::shared_ptr<Category> category;        // Composição
    std::unique_ptr<Recurrence> recurrence;    // Composição
    std::shared_ptr<User> owner;               // Composição - evento pertence a um usuário
    std::vector<std::shared_ptr<User>> participants; // Lista de participantes (incluindo owner)

public:
    // Construtor principal
    Event(const std::string& title, 
          const std::chrono::system_clock::time_point& startDateTime,
          const std::chrono::system_clock::time_point& endDateTime,
          std::shared_ptr<User> owner);

    // Construtor para carregar dados salvos (com ID específico)
    Event(int id, const std::string& title, 
          const std::chrono::system_clock::time_point& startDateTime,
          const std::chrono::system_clock::time_point& endDateTime,
          std::shared_ptr<User> owner);

    // Getters essenciais
    int getId() const;
    const std::string& getTitle() const;
    const std::string& getDescription() const;
    std::chrono::system_clock::time_point getStartDateTime() const;
    std::chrono::system_clock::time_point getEndDateTime() const;
    std::shared_ptr<Category> getCategory() const;
    std::shared_ptr<User> getOwner() const;
    bool isRecurring() const;

    // Getters para participantes
    const std::vector<std::shared_ptr<User>>& getParticipants() const;
    int getParticipantCount() const;
    bool hasParticipant(int userId) const;

    // Setters básicos
    void setTitle(const std::string& newTitle);
    void setDescription(const std::string& newDescription);
    void setDateTimeRange(const std::chrono::system_clock::time_point& start,
                         const std::chrono::system_clock::time_point& end);
    void setDuration(int minutes);
    void setCategory(std::shared_ptr<Category> category);
    void setRecurrence(std::unique_ptr<Recurrence> recurrence);
    void setOwner(std::shared_ptr<User> owner);
    
    // Métodos para gerenciar participantes
    void addParticipant(std::shared_ptr<User> user);
    void removeParticipant(int userId);
    void clearParticipants();
    
    // Métodos de recorrência
    const Recurrence* getRecurrence() const;
    bool hasRecurrence() const;
    std::chrono::system_clock::time_point getNextOccurrence() const;
    
    // Métodos utilitários
    std::chrono::minutes getDuration() const;
    bool isOnDate(const std::chrono::system_clock::time_point& date) const;
    std::string toString() const;
    
    // Sobrecarga de operadores
    bool operator==(const Event& other) const;
    bool operator!=(const Event& other) const;
    bool operator<(const Event& other) const;
    bool operator>(const Event& other) const;
    bool operator<=(const Event& other) const;
    bool operator>=(const Event& other) const;
};

#endif // AGENDA_DOMAIN_EVENT_H