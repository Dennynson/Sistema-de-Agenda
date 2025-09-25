#ifndef AGENDA_DOMAIN_EVENT_H
#define AGENDA_DOMAIN_EVENT_H

#include <string>
#include <chrono>
#include <memory>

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

public:
    // Construtor básico
    Event(const std::string& title, 
          const std::chrono::system_clock::time_point& startDateTime,
          const std::chrono::system_clock::time_point& endDateTime);

    // Getters essenciais
    int getId() const;
    const std::string& getTitle() const;
    std::shared_ptr<Category> getCategory() const;
    std::shared_ptr<User> getOwner() const;
    bool isRecurring() const;

    // Setters básicos
    void setCategory(std::shared_ptr<Category> category);
    void setRecurrence(std::unique_ptr<Recurrence> recurrence);
    void setOwner(std::shared_ptr<User> owner);
};

#endif // AGENDA_DOMAIN_EVENT_H