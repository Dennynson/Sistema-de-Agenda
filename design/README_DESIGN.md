# Sistema de Agenda

**Projeto Acadêmico - Programação Orientada a Objetos**

Demonstração da arquitetura de um sistema de agenda em C++ utilizando Qt 6, focando nos conceitos fundamentais de POO através de headers bem estruturados.

## 🎯 Objetivos do Projeto

Esta etapa demonstra o design arquitetural através de:
- **Headers C++**: Declarações de classes demonstrando conceitos de POO
- **Conceitos POO**: Encapsulamento, herança, polimorfismo e composição
- **Arquitetura em Camadas**: Separação de responsabilidades
- **Smart Pointers**: Gerenciamento moderno de memória
- **Padrões Básicos**: Repository e Strategy (em nível de design)

## ⚙️ Especificações Técnicas

- **Linguagem**: C++17
- **Framework GUI**: Qt 6
- **Build System**: CMake 3.16+
- **Escopo**: Headers e documentação de arquitetura

### 🔧 Compilação

**Status dos Headers:**
- ✅ **Domain + Interfaces + Persistence** (12/15): Compilam completamente
- ⚠️ **GUI Headers** (3/15): Requerem Qt6 para compilação completa
- 📝 **Nota**: CMakeLists.txt detecta Qt6 automaticamente (`find_package(Qt6 QUIET)`)
- 🎯 **Desenvolvimento futuro**: Qt6 será instalado para GUI funcional

## 🏗️ Estrutura das Classes

### Domínio (Domain)
- **Event**: Classe principal que demonstra composição com Category, Recurrence e User
- **User**: Entidade representando o proprietário dos eventos
- **Category**: Hierarquia auto-referenciada (categorias podem ter subcategorias)
- **Recurrence**: Classe base abstrata para demonstrar herança e polimorfismo

### Interfaces
- **IEventRepository**: Interface para operações básicas de eventos
- **ICategoryRepository**: Interface para gerenciamento de categorias
- **IUserRepository**: Interface para gerenciamento de usuários
- **ICalendarService**: Interface para serviços de calendário

### Implementações
- **FileEventRepository**: Implementação concreta de IEventRepository
- **FileCategoryRepository**: Implementação concreta de ICategoryRepository
- **FileUserRepository**: Implementação concreta de IUserRepository
- **CalendarService**: Implementação concreta de ICalendarService

### Interface Gráfica (GUI)
- **MainWindow**: Janela principal herdando de QMainWindow
- **CalendarWidget**: Widget de calendário herdando de QWidget
- **EventFormDialog**: Dialog para eventos herdando de QDialog

## 📋 Conceitos POO Demonstrados

### 1. Encapsulamento
```cpp
class Event {
private:
    std::string title;                          // Dados encapsulados
    std::shared_ptr<Category> category;         // Acesso controlado
public:
    const std::string& getTitle() const;        // Interface pública controlada
    void setTitle(const std::string& title);   // Validação de entrada
};
```

### 2. Composição (Preferida sobre Herança)
```cpp
class Event {
private:
    std::shared_ptr<Category> category;         // Event "tem uma" Category
    std::unique_ptr<Recurrence> recurrence;    // Event "pode ter uma" Recurrence
    std::shared_ptr<User> owner;               // Event "pertence a" User
};
```

### 3. Herança e Polimorfismo
```cpp
class Recurrence {
public:
    virtual ~Recurrence() = default;
    virtual std::chrono::system_clock::time_point 
        getNextOccurrence(const std::chrono::system_clock::time_point& from) const = 0;
};

class DailyRecurrence : public Recurrence {
    // Implementação específica para recorrência diária
};
```

### 4. Abstrações através de Interfaces
```cpp
class IEventRepository {
public:
    virtual ~IEventRepository() = default;
    virtual std::vector<std::unique_ptr<Event>> findAll() const = 0;
    virtual void save(const Event& event) = 0;
};
```

## 🏛️ Arquitetura em Camadas

```
┌─────────────────┐
│   GUI (Qt)      │ ← Apresentação e interação
├─────────────────┤
│   Services      │ ← Lógica de aplicação
├─────────────────┤
│   Repositories  │ ← Persistência de dados
├─────────────────┤
│   Interfaces    │ ← Contratos abstratos
├─────────────────┤
│   Domain        │ ← Entidades de negócio
└─────────────────┘
```

## 🔧 Estrutura de Arquivos

```
src/
├── domain/
│   ├── Event.h              # Entidade principal
│   ├── User.h               # Entidade de usuário
│   ├── Category.h           # Hierarquia de categorias
│   └── Recurrence.h         # Padrão Strategy
├── interfaces/
│   ├── IEventRepository.h   # Contrato para eventos
│   ├── ICategoryRepository.h # Contrato para categorias
│   ├── IUserRepository.h    # Contrato para usuários
│   └── ICalendarService.h   # Contrato para serviços
├── persistence/
│   ├── FileEventRepository.h    # Implementação de persistência
│   ├── FileCategoryRepository.h
│   ├── FileUserRepository.h
│   └── CalendarService.h
├── gui/
│   ├── MainWindow.h         # Janela principal Qt
│   ├── CalendarWidget.h     # Widget de calendário
│   └── EventFormDialog.h    # Dialog de eventos
└── CMakeLists.txt           # Configuração de build
```

## ⚡ Compilação e Testes

### Pré-requisitos
- CMake 3.16+
- Qt 6
- Compilador C++17

### Build
```bash
mkdir build && cd build
cmake ..
make
```

### Teste de Compilação
```bash
g++ -std=c++17 -I../src compilation_test.cpp -o test
./test
```

## 📝 Conceitos Aplicados

### Smart Pointers
- **`std::unique_ptr<>`**: Propriedade exclusiva (Recurrence em Event)
- **`std::shared_ptr<>`**: Propriedade compartilhada (Category em Event)
- **Raw pointers**: Apenas para widgets Qt (gerenciados pelo framework)

### Padrões de Design
- **Repository Pattern**: Abstração da persistência
- **Strategy Pattern**: Diferentes tipos de recorrência
- **Composition over Inheritance**: Event compõe ao invés de herdar

### Princípios SOLID
- **SRP**: Cada classe tem uma responsabilidade única
- **OCP**: Extensível através de herança (Recurrence)
- **DIP**: Dependência de abstrações (interfaces)

## 🎓 Aspectos Acadêmicos

Este projeto foca em:

1. **Design de Classes**: Headers bem estruturados demonstrando POO
2. **Arquitetura Modular**: Separação clara de responsabilidades
3. **Conceitos Modernos**: Smart pointers e práticas C++17
4. **Documentação**: UML e relatório de arquitetura
5. **Organização**: Estrutura de projeto profissional

**Próximas Etapas** (futuras):
- Implementação dos métodos
- Interface gráfica funcional
- Testes unitários
- Persistência real

---
*Este é um projeto acadêmico para demonstração de conceitos de Programação Orientada a Objetos em C++.*