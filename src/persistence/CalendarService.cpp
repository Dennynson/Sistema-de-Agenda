#include "persistence/CalendarService.h"
#include "domain/Event.h"
#include "domain/User.h" 
#include "domain/Category.h"
#include "domain/Recurrence.h"
#include "exceptions/AgendaExceptions.h"
#include <algorithm>
#include <chrono>

CalendarService::CalendarService(std::shared_ptr<IEventRepository> eventRepository,
                                std::shared_ptr<ICategoryRepository> categoryRepository,
                                std::shared_ptr<IUserRepository> userRepository)
    : eventRepository(eventRepository), 
      categoryRepository(categoryRepository),
      userRepository(userRepository) {
    
    if (!eventRepository || !categoryRepository || !userRepository) {
        throw Agenda::InvalidDataException("repositories", "All repositories must be provided");
    }
}

std::vector<std::unique_ptr<Event>> CalendarService::getAllEvents() const {
    try {
        return eventRepository->findAll();
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to retrieve events: " + std::string(e.what()));
    }
}

std::unique_ptr<Event> CalendarService::createEvent(const std::string& title) {
    try {
        // Criar um usuário padrão se não houver usuários
        auto users = userRepository->findAll();
        std::shared_ptr<User> defaultUser;
        
        if (users.empty()) {
            defaultUser = std::make_shared<User>("Default User", "default@agenda.com");
            userRepository->save(*defaultUser);
        } else {
            defaultUser = users[0];
        }
        
        // Criar evento com horário padrão (próxima hora)
        auto now = std::chrono::system_clock::now();
        auto nextHour = now + std::chrono::hours(1);
        auto endTime = nextHour + std::chrono::hours(1);
        
        auto event = std::make_unique<Event>(title, nextHour, endTime, defaultUser);
        
        // Salvar no repositório
        int eventId = eventRepository->save(*event);
        
        // Retornar cópia do evento criado
        return eventRepository->findById(eventId);
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to create event: " + std::string(e.what()));
    }
}

bool CalendarService::deleteEvent(int eventId) {
    try {
        return eventRepository->remove(eventId);
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to delete event: " + std::string(e.what()));
    }
}

// Métodos adicionais de alto nível para facilitar uso

int CalendarService::createUser(const std::string& name, const std::string& email) {
    try {
        // Verificar se email já existe
        auto existingUser = userRepository->findByEmail(email);
        if (existingUser) {
            throw Agenda::InvalidDataException("email", "Email already exists");
        }
        
        auto user = std::make_shared<User>(name, email);
        return userRepository->save(*user);
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to create user: " + std::string(e.what()));
    }
}

int CalendarService::createCategory(const std::string& name, const std::string& color) {
    try {
        auto category = std::make_shared<Category>(name, color);
        return categoryRepository->save(*category);
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to create category: " + std::string(e.what()));
    }
}

int CalendarService::createEventDetailed(const std::string& title,
                                        const std::string& description,
                                        const std::chrono::system_clock::time_point& startTime,
                                        const std::chrono::system_clock::time_point& endTime,
                                        int userId,
                                        int categoryId) {
    try {
        // Buscar usuário
        auto user = userRepository->findById(userId);
        if (!user) {
            throw Agenda::UserNotFoundException(userId);
        }
        
        // Buscar categoria (opcional)
        std::shared_ptr<Category> category = nullptr;
        if (categoryId > 0) {
            category = categoryRepository->findById(categoryId);
            if (!category) {
                throw Agenda::CategoryNotFoundException(categoryId);
            }
        }
        
        // Criar evento
        auto event = std::make_unique<Event>(title, startTime, endTime, user);
        event->setDescription(description);
        
        if (category) {
            event->setCategory(category);
        }
        
        // Salvar
        return eventRepository->save(*event);
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to create detailed event: " + std::string(e.what()));
    }
}

std::vector<std::unique_ptr<Event>> CalendarService::getEventsForDate(
    const std::chrono::system_clock::time_point& date) const {
    
    try {
        return eventRepository->findByDate(date);
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to get events for date: " + std::string(e.what()));
    }
}

std::vector<std::unique_ptr<Event>> CalendarService::getEventsForUser(int userId) const {
    try {
        // Verificar se usuário existe
        auto user = userRepository->findById(userId);
        if (!user) {
            throw Agenda::UserNotFoundException(userId);
        }
        
        return eventRepository->findByUser(userId);
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to get events for user: " + std::string(e.what()));
    }
}

std::vector<std::unique_ptr<Event>> CalendarService::getEventsForCategory(int categoryId) const {
    try {
        // Verificar se categoria existe
        auto category = categoryRepository->findById(categoryId);
        if (!category) {
            throw Agenda::CategoryNotFoundException(categoryId);
        }
        
        return eventRepository->findByCategory(categoryId);
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to get events for category: " + std::string(e.what()));
    }
}

std::vector<std::shared_ptr<User>> CalendarService::getAllUsers() const {
    try {
        return userRepository->findAll();
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to get users: " + std::string(e.what()));
    }
}

std::vector<std::shared_ptr<Category>> CalendarService::getAllCategories() const {
    try {
        return categoryRepository->findAll();
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to get categories: " + std::string(e.what()));
    }
}

bool CalendarService::deleteUser(int userId) {
    try {
        // Verificar se usuário tem eventos
        auto userEvents = eventRepository->findByUser(userId);
        if (!userEvents.empty()) {
            throw Agenda::InvalidDataException("user", 
                "Cannot delete user with existing events. Delete events first.");
        }
        
        return userRepository->remove(userId);
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to delete user: " + std::string(e.what()));
    }
}

bool CalendarService::deleteCategory(int categoryId) {
    try {
        // Verificar se categoria tem eventos
        auto categoryEvents = eventRepository->findByCategory(categoryId);
        if (!categoryEvents.empty()) {
            throw Agenda::InvalidDataException("category", 
                "Cannot delete category with existing events. Reassign events first.");
        }
        
        return categoryRepository->remove(categoryId);
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to delete category: " + std::string(e.what()));
    }
}

bool CalendarService::addRecurrenceToEvent(int eventId, RecurrenceType type, int interval) {
    try {
        auto event = eventRepository->findById(eventId);
        if (!event) {
            throw Agenda::EventNotFoundException(eventId);
        }
        
        std::unique_ptr<Recurrence> recurrence;
        switch (type) {
            case RecurrenceType::DAILY:
                recurrence = std::make_unique<DailyRecurrence>(interval);
                break;
            case RecurrenceType::WEEKLY:
                recurrence = std::make_unique<WeeklyRecurrence>(interval);
                break;
            case RecurrenceType::MONTHLY:
                recurrence = std::make_unique<MonthlyRecurrence>(interval);
                break;
            default:
                throw Agenda::InvalidDataException("recurrence type", "Invalid recurrence type");
        }
        
        event->setRecurrence(std::move(recurrence));
        updateEvent(*event);
        
        return true;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to add recurrence to event: " + std::string(e.what()));
    }
}

std::string CalendarService::getSystemStats() const {
    try {
        auto users = getAllUsers();
        auto categories = getAllCategories();
        auto events = getAllEvents();
        
        std::ostringstream stats;
        stats << "=== ESTATÍSTICAS DO SISTEMA DE AGENDA ===" << std::endl;
        stats << "Usuários: " << users.size() << std::endl;
        stats << "Categorias: " << categories.size() << std::endl;
        stats << "Eventos: " << events.size() << std::endl;
        
        // Contar eventos recorrentes
        int recurringEvents = 0;
        for (const auto& event : events) {
            if (event->hasRecurrence()) {
                recurringEvents++;
            }
        }
        stats << "Eventos Recorrentes: " << recurringEvents << std::endl;
        
        return stats.str();
        
    } catch (const std::exception& e) {
        return "Failed to generate statistics: " + std::string(e.what());
    }
}

bool CalendarService::updateEvent(const Event& event) {
    try {
        return eventRepository->save(event) > 0;
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to update event: " + std::string(e.what()));
    }
}