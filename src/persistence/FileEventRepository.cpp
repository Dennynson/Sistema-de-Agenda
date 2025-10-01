#include "persistence/FileEventRepository.h"
#include "domain/Event.h"
#include "domain/User.h"
#include "domain/Category.h"
#include "domain/Recurrence.h"
#include "exceptions/AgendaExceptions.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <iostream>

FileEventRepository::FileEventRepository(const std::string& filePath, 
                                      std::shared_ptr<IUserRepository> userRepo,
                                      std::shared_ptr<ICategoryRepository> categoryRepo) 
    : filePath(filePath), userRepository(userRepo), categoryRepository(categoryRepo) {
    // Criar arquivo se não existir
    std::ifstream file(filePath);
    if (!file.good()) {
        std::ofstream newFile(filePath);
        if (!newFile.good()) {
            throw Agenda::PersistenceException("Cannot create events file: " + filePath);
        }
        newFile << "[]"; // JSON array vazio
        newFile.close();
    }
}

int FileEventRepository::save(const Event& event) {
    try {
        auto events = findAll();
        
        // Verificar se é update ou insert
        bool isUpdate = false;
        int originalPosition = -1;
        for (int i = 0; i < events.size(); i++) {
            if (events[i]->getId() == event.getId()) {
                // Update: remover o antigo e lembrar a posição
                originalPosition = i;
                events.erase(events.begin() + i);
                isUpdate = true;
                break;
            }
        }
        
        // Criar novo evento preservando o ID original
        auto newEvent = std::make_unique<Event>(
            event.getId(),     // ← PRESERVAR ID EXISTENTE!
            event.getTitle(),
            event.getStartDateTime(), 
            event.getEndDateTime(),
            event.getOwner()
        );
        
        // Copiar propriedades adicionais
        if (event.getCategory()) {
            newEvent->setCategory(event.getCategory());
        }
        if (!event.getDescription().empty()) {
            newEvent->setDescription(event.getDescription());
        }
        if (event.hasRecurrence()) {
            newEvent->setRecurrence(event.getRecurrence()->clone());
        }
        
        // Copiar participantes (limpar primeiro para evitar duplicar owner)
        newEvent->clearParticipants();
        for (const auto& participant : event.getParticipants()) {
            newEvent->addParticipant(participant);
        }
        
        // Inserir na posição original se for update, senão adicionar no final
        if (isUpdate && originalPosition >= 0) {
            events.insert(events.begin() + originalPosition, std::move(newEvent));
        } else {
            events.push_back(std::move(newEvent));
        }
        
        saveAll(events);
        return event.getId();
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to save event: " + std::string(e.what()));
    }
}

std::unique_ptr<Event> FileEventRepository::findById(int eventId) const {
    try {
        auto events = findAll();
        auto it = std::find_if(events.begin(), events.end(),
            [eventId](const std::unique_ptr<Event>& event) {
                return event->getId() == eventId;
            });
        
        if (it != events.end()) {
            // Retornar cópia do evento encontrado
            auto& foundEvent = **it;
            auto newEvent = std::make_unique<Event>(
                foundEvent.getId(),        // ← PRESERVAR O ID!
                foundEvent.getTitle(),
                foundEvent.getStartDateTime(), 
                foundEvent.getEndDateTime(),
                foundEvent.getOwner()
            );
            
            // Copiar propriedades adicionais
            if (foundEvent.getCategory()) {
                newEvent->setCategory(foundEvent.getCategory());
            }
            if (!foundEvent.getDescription().empty()) {
                newEvent->setDescription(foundEvent.getDescription());
            }
            if (foundEvent.hasRecurrence()) {
                newEvent->setRecurrence(foundEvent.getRecurrence()->clone());
            }
            
            // Copiar participantes (limpar primeiro para evitar duplicar owner)
            newEvent->clearParticipants();
            for (const auto& participant : foundEvent.getParticipants()) {
                newEvent->addParticipant(participant);
            }
            
            return newEvent;
        }
        
        return nullptr;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to find event by ID: " + std::string(e.what()));
    }
}

std::vector<std::unique_ptr<Event>> FileEventRepository::findAll() const {
    try {
        std::vector<std::unique_ptr<Event>> events;
        
        std::ifstream file(filePath);
        if (!file.good()) {
            return events; // Arquivo não existe, retorna lista vazia
        }
        
        std::string line;
        while (std::getline(file, line)) {
            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);
            
            if (line.empty() || line == "[" || line == "]") continue;
            
            // Remover vírgula no final se existir
            if (line.back() == ',') {
                line.pop_back();
            }
            
            auto event = parseEventFromJson(line);
            if (event) {
                events.push_back(std::move(event));
            }
        }
        
        return events;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to load events: " + std::string(e.what()));
    }
}

std::vector<std::unique_ptr<Event>> FileEventRepository::findByDate(
    const std::chrono::system_clock::time_point& date) const {
    
    try {
        auto allEvents = findAll();
        std::vector<std::unique_ptr<Event>> dateEvents;
        
        for (auto& event : allEvents) {
            if (event->isOnDate(date)) {
                // Criar nova cópia manualmente
                auto newEvent = std::make_unique<Event>(
                    event->getTitle(),
                    event->getStartDateTime(), 
                    event->getEndDateTime(),
                    event->getOwner()
                );
                
                // Copiar propriedades adicionais
                if (event->getCategory()) {
                    newEvent->setCategory(event->getCategory());
                }
                if (!event->getDescription().empty()) {
                    newEvent->setDescription(event->getDescription());
                }
                
                dateEvents.push_back(std::move(newEvent));
            }
        }
        
        return dateEvents;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to find events by date: " + std::string(e.what()));
    }
}

std::vector<std::unique_ptr<Event>> FileEventRepository::findByUser(int userId) const {
    try {
        auto allEvents = findAll();
        std::vector<std::unique_ptr<Event>> userEvents;
        
        for (auto& event : allEvents) {
            if (event->getOwner() && event->getOwner()->getId() == userId) {
                // Criar nova cópia manualmente
                auto newEvent = std::make_unique<Event>(
                    event->getTitle(),
                    event->getStartDateTime(), 
                    event->getEndDateTime(),
                    event->getOwner()
                );
                
                // Copiar propriedades adicionais
                if (event->getCategory()) {
                    newEvent->setCategory(event->getCategory());
                }
                if (!event->getDescription().empty()) {
                    newEvent->setDescription(event->getDescription());
                }
                
                userEvents.push_back(std::move(newEvent));
            }
        }
        
        return userEvents;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to find events by user: " + std::string(e.what()));
    }
}

std::vector<std::unique_ptr<Event>> FileEventRepository::findByCategory(int categoryId) const {
    try {
        auto allEvents = findAll();
        std::vector<std::unique_ptr<Event>> categoryEvents;
        
        for (auto& event : allEvents) {
            if (event->getCategory() && event->getCategory()->getId() == categoryId) {
                // Criar nova cópia manualmente
                auto newEvent = std::make_unique<Event>(
                    event->getTitle(),
                    event->getStartDateTime(), 
                    event->getEndDateTime(),
                    event->getOwner()
                );
                
                // Copiar propriedades adicionais
                if (event->getCategory()) {
                    newEvent->setCategory(event->getCategory());
                }
                if (!event->getDescription().empty()) {
                    newEvent->setDescription(event->getDescription());
                }
                
                categoryEvents.push_back(std::move(newEvent));
            }
        }
        
        return categoryEvents;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to find events by category: " + std::string(e.what()));
    }
}

bool FileEventRepository::remove(int eventId) {
    try {
        auto events = findAll();
        auto originalSize = events.size();
        
        events.erase(std::remove_if(events.begin(), events.end(),
            [eventId](const std::unique_ptr<Event>& event) {
                return event->getId() == eventId;
            }), events.end());
        
        if (events.size() < originalSize) {
            saveAll(events);
            return true;
        }
        
        return false;
        
    } catch (const std::exception& e) {
        throw Agenda::PersistenceException("Failed to remove event: " + std::string(e.what()));
    }
}

// Método auxiliar para converter time_point para string
std::string FileEventRepository::timePointToString(const std::chrono::system_clock::time_point& tp) const {
    auto time_t = std::chrono::system_clock::to_time_t(tp);
    std::ostringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

// Método auxiliar para converter string para time_point
std::chrono::system_clock::time_point FileEventRepository::stringToTimePoint(const std::string& str) const {
    std::tm tm = {};
    std::istringstream ss(str);
    ss >> std::get_time(&tm, "%Y-%m-%d %H:%M:%S");
    return std::chrono::system_clock::from_time_t(std::mktime(&tm));
}

// Método auxiliar para parsing JSON simples (versão simplificada)
std::unique_ptr<Event> FileEventRepository::parseEventFromJson(const std::string& jsonLine) const {
    try {
        // Parse JSON básico - na implementação real usaria biblioteca JSON
        // Formato: {"id":1,"title":"Reunião","description":"...","start":"2025-09-27 10:00:00","end":"2025-09-27 11:00:00","userId":1,"categoryId":1}
        
        std::string line = jsonLine;
        if (line.front() == '{') line = line.substr(1);
        if (line.back() == '}') line.pop_back();
        
        int id = 0, userId = 0, categoryId = 0;
        std::string title, description, startStr, endStr, participantIdsStr, recurrenceStr;
        std::vector<int> participantIds;
        
        // Parsing muito simplificado - em produção usar biblioteca JSON
        std::istringstream ss(line);
        std::string token;
        
        // Primeiro, extrair recurrence antes do split normal
        size_t recurrenceStart = line.find("\"recurrence\":");
        if (recurrenceStart != std::string::npos) {
            size_t objStart = line.find('{', recurrenceStart);
            if (objStart != std::string::npos) {
                size_t objEnd = line.find('}', objStart);
                if (objEnd != std::string::npos) {
                    recurrenceStr = line.substr(objStart, objEnd - objStart + 1);
                    // Remover a parte do recurrence da linha para não interferir no parsing normal
                    line.erase(recurrenceStart, objEnd - recurrenceStart + 1);
                }
            } else {
                // Caso seja null, simplesmente remover
                size_t endPos = line.find(',', recurrenceStart);
                if (endPos == std::string::npos) endPos = line.length();
                line.erase(recurrenceStart, endPos - recurrenceStart);
            }
        }
        
        // Parsing simples mas com tratamento especial para participantIds
        // Primeiro, extrair participantIds antes do split normal
        size_t participantStart = line.find("\"participantIds\":");
        if (participantStart != std::string::npos) {
            size_t arrayStart = line.find('[', participantStart);
            size_t arrayEnd = line.find(']', arrayStart);
            if (arrayStart != std::string::npos && arrayEnd != std::string::npos) {
                participantIdsStr = line.substr(arrayStart, arrayEnd - arrayStart + 1);
                // Remover a parte do participantIds da linha para não interferir no parsing normal
                line.erase(participantStart, arrayEnd - participantStart + 1);
            }
        }
        
        // Parsing normal para outros campos
        ss.clear();
        ss.str(line);
        
        while (std::getline(ss, token, ',')) {
            auto colonPos = token.find(':');
            if (colonPos == std::string::npos) continue;
            
            std::string key = token.substr(0, colonPos);
            std::string value = token.substr(colonPos + 1);
            
            // Remover aspas e espaços
            key.erase(std::remove(key.begin(), key.end(), '"'), key.end());
            key.erase(std::remove(key.begin(), key.end(), ' '), key.end());
            
            value.erase(std::remove(value.begin(), value.end(), '"'), value.end());
            value.erase(0, value.find_first_not_of(" "));
            value.erase(value.find_last_not_of(" ") + 1);
            
            if (key == "id") {
                id = std::stoi(value);
            } else if (key == "title") {
                title = value;
            } else if (key == "description") {
                description = value;
            } else if (key == "start") {
                startStr = value;
            } else if (key == "end") {
                endStr = value;
            } else if (key == "userId") {
                userId = std::stoi(value);
            } else if (key == "categoryId" && value != "null") {
                categoryId = std::stoi(value);
            }
        }
        
        // Parsear participantIds se disponível
        if (!participantIdsStr.empty()) {
            // Remover colchetes [1,2,3] -> 1,2,3
            participantIdsStr.erase(std::remove(participantIdsStr.begin(), participantIdsStr.end(), '['), participantIdsStr.end());
            participantIdsStr.erase(std::remove(participantIdsStr.begin(), participantIdsStr.end(), ']'), participantIdsStr.end());
            
            std::istringstream participantStream(participantIdsStr);
            std::string participantId;
            
            while (std::getline(participantStream, participantId, ',')) {
                participantId.erase(0, participantId.find_first_not_of(" "));
                participantId.erase(participantId.find_last_not_of(" ") + 1);
                if (!participantId.empty()) {
                    participantIds.push_back(std::stoi(participantId));
                }
            }
        }
        
        if (id > 0 && !title.empty() && !startStr.empty() && !endStr.empty() && userId > 0) {
            // Buscar usuário real do repository
            auto user = userRepository->findById(userId);
            if (!user) {
                // Se usuário não encontrado, criar temporário como fallback
                user = std::make_shared<User>("User " + std::to_string(userId), "user" + std::to_string(userId) + "@email.com");
            }
            
            auto startTime = stringToTimePoint(startStr);
            auto endTime = stringToTimePoint(endStr);
            
            auto event = std::make_unique<Event>(id, title, startTime, endTime, user);
            event->setDescription(description);
            
            // Adicionar participantes extras (além do owner que já foi adicionado automaticamente)
            for (int participantId : participantIds) {
                if (participantId != userId) { // Não adicionar owner novamente
                    auto participant = userRepository->findById(participantId);
                    if (participant) {
                        event->addParticipant(participant);
                    }
                }
            }
            
            // Buscar e associar categoria se categoryId foi especificado
            if (categoryId > 0) {
                auto category = categoryRepository->findById(categoryId);
                if (category) {
                    event->setCategory(category);
                }
            }
            
            // Processar recorrência se disponível
            if (!recurrenceStr.empty()) {
                // Parse básico do JSON da recorrência {"type":"daily","interval":2}
                std::string recurrenceType;
                int interval = 1;
                
                // Remover chaves
                std::string recData = recurrenceStr;
                if (recData.front() == '{') recData = recData.substr(1);
                if (recData.back() == '}') recData.pop_back();
                
                std::istringstream recStream(recData);
                std::string recToken;
                
                while (std::getline(recStream, recToken, ',')) {
                    auto colonPos = recToken.find(':');
                    if (colonPos == std::string::npos) continue;
                    
                    std::string key = recToken.substr(0, colonPos);
                    std::string value = recToken.substr(colonPos + 1);
                    
                    // Remover aspas e espaços
                    key.erase(std::remove(key.begin(), key.end(), '"'), key.end());
                    key.erase(std::remove(key.begin(), key.end(), ' '), key.end());
                    value.erase(std::remove(value.begin(), value.end(), '"'), value.end());
                    value.erase(0, value.find_first_not_of(" "));
                    value.erase(value.find_last_not_of(" ") + 1);
                    
                    if (key == "type") {
                        recurrenceType = value;
                    } else if (key == "interval") {
                        interval = std::stoi(value);
                    }
                }
                
                // Criar objeto de recorrência
                std::unique_ptr<Recurrence> recurrence;
                if (recurrenceType == "daily") {
                    recurrence = std::make_unique<DailyRecurrence>(interval);
                } else if (recurrenceType == "weekly") {
                    recurrence = std::make_unique<WeeklyRecurrence>(interval);
                } else if (recurrenceType == "monthly") {
                    recurrence = std::make_unique<MonthlyRecurrence>(interval);
                }
                
                if (recurrence) {
                    event->setRecurrence(std::move(recurrence));
                }
            }
            
            return event;
        }
        
        return nullptr;
        
    } catch (const std::exception&) {
        return nullptr; // Linha inválida, ignora
    }
}

// Método auxiliar para salvar todos os eventos
void FileEventRepository::saveAll(const std::vector<std::unique_ptr<Event>>& events) {
    std::ofstream file(filePath);
    if (!file.good()) {
        throw Agenda::PersistenceException("Cannot write to events file: " + filePath);
    }
    
    file << "[\n";
    for (size_t i = 0; i < events.size(); ++i) {
        const auto& event = events[i];
        file << "  {\"id\":" << event->getId() 
             << ",\"title\":\"" << event->getTitle() 
             << "\",\"description\":\"" << event->getDescription()
             << "\",\"start\":\"" << timePointToString(event->getStartDateTime())
             << "\",\"end\":\"" << timePointToString(event->getEndDateTime())
             << "\",\"userId\":" << event->getOwner()->getId();
        
        if (event->getCategory()) {
            file << ",\"categoryId\":" << event->getCategory()->getId();
        } else {
            file << ",\"categoryId\":null";
        }
        
        // Salvar participantes
        file << ",\"participantIds\":[";
        const auto& participants = event->getParticipants();
        for (size_t j = 0; j < participants.size(); ++j) {
            file << participants[j]->getId();
            if (j < participants.size() - 1) {
                file << ",";
            }
        }
        file << "]";
        
        // Salvar recorrência
        if (event->hasRecurrence()) {
            const auto& recurrence = event->getRecurrence();
            file << ",\"recurrence\":{";
            file << "\"type\":";
            switch (recurrence->getType()) {
                case RecurrenceType::DAILY:
                    file << "\"daily\"";
                    break;
                case RecurrenceType::WEEKLY:
                    file << "\"weekly\"";
                    break;
                case RecurrenceType::MONTHLY:
                    file << "\"monthly\"";
                    break;
            }
            file << ",\"interval\":" << recurrence->getInterval();
            file << "}";
        } else {
            file << ",\"recurrence\":null";
        }
        
        file << "}";
        
        if (i < events.size() - 1) {
            file << ",";
        }
        file << "\n";
    }
    file << "]\n";
    
    file.close();
}