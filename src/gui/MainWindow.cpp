#include "gui/MainWindow.h"
#include "gui/CalendarWidget.h"
#include "gui/EventFormDialog.h"
#include "persistence/CalendarService.h"
#include "persistence/FileEventRepository.h"
#include "persistence/FileUserRepository.h"
#include "persistence/FileCategoryRepository.h"
#include "domain/Event.h"
#include "domain/User.h"
#include "domain/Category.h"
#include "domain/Recurrence.h"

#include <QApplication>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QListWidget>
#include <QListWidgetItem>
#include <QInputDialog>  // Para dialogs de edição
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QInputDialog>
#include <QLineEdit>
#include <QAction>
#include <QKeySequence>
#include <QColor>
#include <QRandomGenerator>
#include <QStringList>
#include <memory>

MainWindow::MainWindow(std::shared_ptr<ICalendarService> calendarService, QWidget *parent) 
    : QMainWindow(parent), calendarService(calendarService)
{
    setWindowTitle("Sistema de Agenda - Interface Gráfica v3.0");
    setMinimumSize(1200, 800);
    
    // Configurar interface
    setupUI();
    setupMenuBar();
    setupStatusBar();
    
    // Carregar dados iniciais - comentado temporariamente para debug
    // refreshAll();
    
    statusBar()->showMessage("Sistema carregado com sucesso!", 3000);
}

void MainWindow::setupUI()
{
    // Widget central
    auto centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    // Layout principal horizontal
    auto mainLayout = new QHBoxLayout(centralWidget);
    
    // Splitter principal (3 painéis)
    auto mainSplitter = new QSplitter(Qt::Horizontal, this);
    mainLayout->addWidget(mainSplitter);
    
    // === PAINEL ESQUERDO: NAVEGAÇÃO E AÇÕES ===
    auto leftPanel = new QWidget();
    leftPanel->setMaximumWidth(280);
    leftPanel->setMinimumWidth(250);
    leftPanel->setStyleSheet("QWidget { background-color: #f8f9fa; border-right: 1px solid #dee2e6; }");
    
    auto leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(15, 15, 15, 15);
    leftLayout->setSpacing(10);
    
    // Título do sistema
    auto titleLabel = new QLabel("<h2 style='color: #495057;'>📅 Sistema de Agenda</h2>");
    titleLabel->setAlignment(Qt::AlignCenter);
    leftLayout->addWidget(titleLabel);
    
    // Seção de ações rápidas
    auto actionsLabel = new QLabel("<b style='color: #6c757d;'>⚡ Ações Rápidas:</b>");
    leftLayout->addWidget(actionsLabel);
    
    // Botões principais
    auto btnCreateEvent = new QPushButton("📅 Criar Evento");
    auto btnCreateUser = new QPushButton("👤 Criar Usuário");
    auto btnCreateCategory = new QPushButton("🏷️ Criar Categoria");
    
    // Estilizar botões
    QString buttonStyle = "QPushButton { "
                         "background-color: %1; "
                         "color: white; "
                         "border: none; "
                         "padding: 12px; "
                         "font-size: 14px; "
                         "font-weight: bold; "
                         "border-radius: 6px; "
                         "} "
                         "QPushButton:hover { background-color: %2; } "
                         "QPushButton:pressed { background-color: %3; }";
    
    btnCreateEvent->setStyleSheet(buttonStyle.arg("#28a745", "#218838", "#1e7e34"));
    btnCreateUser->setStyleSheet(buttonStyle.arg("#007bff", "#0056b3", "#004085"));
    btnCreateCategory->setStyleSheet(buttonStyle.arg("#fd7e14", "#e55a00", "#cc5200"));
    
    btnCreateEvent->setMinimumHeight(45);
    btnCreateUser->setMinimumHeight(45);
    btnCreateCategory->setMinimumHeight(45);
    
    leftLayout->addWidget(btnCreateEvent);
    leftLayout->addWidget(btnCreateUser);
    leftLayout->addWidget(btnCreateCategory);
    
    // Espaçador
    leftLayout->addWidget(new QLabel(""));
    
    // Seção de usuários
    auto usersLabel = new QLabel("<b style='color: #6c757d;'>👥 Usuários:</b>");
    leftLayout->addWidget(usersLabel);
    
    usersList = new QListWidget();
    usersList->setMaximumHeight(150);
    usersList->setAlternatingRowColors(true);
    usersList->setStyleSheet("QListWidget { border: 1px solid #ced4da; border-radius: 4px; }");
    leftLayout->addWidget(usersList);
    
    // Botões para gerenciar usuários
    QHBoxLayout* userButtonsLayout = new QHBoxLayout();
    auto btnEditUser = new QPushButton("✏️ Editar");
    auto btnDeleteUser = new QPushButton("🗑️ Excluir");
    
    btnEditUser->setStyleSheet("QPushButton { background-color: #17a2b8; color: white; border: none; border-radius: 4px; padding: 4px 8px; font-size: 11px; }"
                              "QPushButton:hover { background-color: #138496; }"
                              "QPushButton:pressed { background-color: #117a8b; }");
    btnDeleteUser->setStyleSheet("QPushButton { background-color: #dc3545; color: white; border: none; border-radius: 4px; padding: 4px 8px; font-size: 11px; }"
                                "QPushButton:hover { background-color: #c82333; }"
                                "QPushButton:pressed { background-color: #bd2130; }");
    
    userButtonsLayout->addWidget(btnEditUser);
    userButtonsLayout->addWidget(btnDeleteUser);
    leftLayout->addLayout(userButtonsLayout);
    
    // Seção de categorias
    auto categoriesLabel = new QLabel("<b style='color: #6c757d;'>🏷️ Categorias:</b>");
    leftLayout->addWidget(categoriesLabel);
    
    categoriesList = new QListWidget();
    categoriesList->setMaximumHeight(150);
    categoriesList->setAlternatingRowColors(true);
    categoriesList->setStyleSheet("QListWidget { border: 1px solid #ced4da; border-radius: 4px; }");
    leftLayout->addWidget(categoriesList);
    
    // Botões para gerenciar categorias
    QHBoxLayout* categoryButtonsLayout = new QHBoxLayout();
    auto btnEditCategory = new QPushButton("✏️ Editar");
    auto btnDeleteCategory = new QPushButton("🗑️ Excluir");
    
    btnEditCategory->setStyleSheet("QPushButton { background-color: #17a2b8; color: white; border: none; border-radius: 4px; padding: 4px 8px; font-size: 11px; }"
                                  "QPushButton:hover { background-color: #138496; }"
                                  "QPushButton:pressed { background-color: #117a8b; }");
    btnDeleteCategory->setStyleSheet("QPushButton { background-color: #dc3545; color: white; border: none; border-radius: 4px; padding: 4px 8px; font-size: 11px; }"
                                    "QPushButton:hover { background-color: #c82333; }"
                                    "QPushButton:pressed { background-color: #bd2130; }");
    
    categoryButtonsLayout->addWidget(btnEditCategory);
    categoryButtonsLayout->addWidget(btnDeleteCategory);
    leftLayout->addLayout(categoryButtonsLayout);
    
    // Empurrar conteúdo para cima
    leftLayout->addStretch();
    
    mainSplitter->addWidget(leftPanel);
    
    // === PAINEL CENTRAL: CALENDÁRIO ===
    calendarWidget = new CalendarWidget(calendarService, this);
    mainSplitter->addWidget(calendarWidget);
    
    // === PAINEL DIREITO: EVENTOS ===
    auto rightPanel = new QWidget();
    rightPanel->setMinimumWidth(350);
    rightPanel->setMaximumWidth(400);
    rightPanel->setStyleSheet("QWidget { background-color: #f8f9fa; border-left: 1px solid #dee2e6; }");
    
    auto rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setContentsMargins(15, 15, 15, 15);
    rightLayout->setSpacing(10);
    
    // Título da seção de eventos
    auto eventsTitle = new QLabel("<h3 style='color: #495057;'>📋 Lista de Eventos</h3>");
    eventsTitle->setAlignment(Qt::AlignCenter);
    rightLayout->addWidget(eventsTitle);
    
    // === SEÇÃO DE BUSCA ===
    auto searchLabel = new QLabel("<b style='color: #6c757d;'>🔍 Buscar Eventos:</b>");
    rightLayout->addWidget(searchLabel);
    
    // Caixa de busca
    searchBox = new QLineEdit();
    searchBox->setPlaceholderText("Digite para buscar eventos...");
    searchBox->setStyleSheet("QLineEdit { "
                           "background-color: white; "
                           "color: black; "
                           "border: 2px solid #ced4da; "
                           "border-radius: 6px; "
                           "padding: 8px; "
                           "font-size: 14px; "
                           "} "
                           "QLineEdit:focus { "
                           "border-color: #007bff; "
                           "background-color: white; "
                           "color: black; "
                           "}");
    rightLayout->addWidget(searchBox);
    
    // Filtro de busca
    searchFilter = new QComboBox();
    searchFilter->addItem("🔍 Todos os campos", "all");
    searchFilter->addItem("📝 Título", "title");
    searchFilter->addItem("🏷️ Categoria", "category");
    searchFilter->addItem("👥 Participantes", "participants");
    searchFilter->addItem("📅 Data", "date");
    searchFilter->setStyleSheet("QComboBox { "
                              "background-color: white; "
                              "color: black; "
                              "border: 2px solid #ced4da; "
                              "border-radius: 6px; "
                              "padding: 6px; "
                              "font-size: 13px; "
                              "} "
                              "QComboBox:focus { "
                              "border-color: #007bff; "
                              "background-color: white; "
                              "color: black; "
                              "} "
                              "QComboBox::drop-down { "
                              "background-color: white; "
                              "} "
                              "QComboBox::down-arrow { "
                              "color: black; "
                              "} "
                              "QComboBox QAbstractItemView { "
                              "background-color: white; "
                              "color: black; "
                              "border: 1px solid #ced4da; "
                              "selection-background-color: #007bff; "
                              "selection-color: white; "
                              "}");
    rightLayout->addWidget(searchFilter);
    
    // Espaçador pequeno
    rightLayout->addWidget(new QLabel(""));
    
    // Lista de eventos
    eventsList = new QListWidget();
    eventsList->setAlternatingRowColors(true);
    eventsList->setStyleSheet("QListWidget { border: 1px solid #ced4da; border-radius: 4px; }");
    rightLayout->addWidget(eventsList);
    
    // Botões de ação para eventos
    auto eventButtonsLayout = new QHBoxLayout();
    eventButtonsLayout->setSpacing(8);
    
    auto btnEditEvent = new QPushButton("✏️ Editar");
    auto btnDeleteEvent = new QPushButton("🗑️ Excluir");
    auto btnRefresh = new QPushButton("🔄 Atualizar");
    
    btnEditEvent->setStyleSheet(buttonStyle.arg("#ffc107", "#e0a800", "#d39e00"));
    btnDeleteEvent->setStyleSheet(buttonStyle.arg("#dc3545", "#c82333", "#bd2130"));
    btnRefresh->setStyleSheet(buttonStyle.arg("#6f42c1", "#5a32a3", "#4e2a8e"));
    
    btnEditEvent->setMinimumHeight(35);
    btnDeleteEvent->setMinimumHeight(35);
    btnRefresh->setMinimumHeight(35);
    
    eventButtonsLayout->addWidget(btnEditEvent);
    eventButtonsLayout->addWidget(btnDeleteEvent);
    eventButtonsLayout->addWidget(btnRefresh);
    
    rightLayout->addLayout(eventButtonsLayout);
    
    mainSplitter->addWidget(rightPanel);
    
    // Definir proporções do splitter
    mainSplitter->setStretchFactor(0, 0); // Painel esquerdo: fixo
    mainSplitter->setStretchFactor(1, 1); // Calendário: expansível
    mainSplitter->setStretchFactor(2, 0); // Painel direito: semi-fixo
    
    // Conectar sinais dos botões principais
    connect(btnCreateEvent, &QPushButton::clicked, this, &MainWindow::createEvent);
    connect(btnCreateUser, &QPushButton::clicked, this, &MainWindow::createUser);
    connect(btnCreateCategory, &QPushButton::clicked, this, &MainWindow::createCategory);
    connect(btnEditEvent, &QPushButton::clicked, this, &MainWindow::editEvent);
    connect(btnDeleteEvent, &QPushButton::clicked, this, &MainWindow::deleteEvent);
    connect(btnRefresh, &QPushButton::clicked, this, &MainWindow::refreshAll);
    
    // Conectar botões de usuários e categorias
    connect(btnEditUser, &QPushButton::clicked, this, &MainWindow::editUser);
    connect(btnDeleteUser, &QPushButton::clicked, this, &MainWindow::deleteUser);
    connect(btnEditCategory, &QPushButton::clicked, this, &MainWindow::editCategory);
    connect(btnDeleteCategory, &QPushButton::clicked, this, &MainWindow::deleteCategory);
    
    // Conectar double-click nas listas
    connect(eventsList, &QListWidget::itemDoubleClicked, this, &MainWindow::editEvent);
    connect(usersList, &QListWidget::itemDoubleClicked, this, &MainWindow::editUser);
    connect(categoriesList, &QListWidget::itemDoubleClicked, this, &MainWindow::editCategory);
    
    // Conectar sinais de busca
    connect(searchBox, &QLineEdit::textChanged, this, &MainWindow::onSearchTextChanged);
    connect(searchFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onSearchFilterChanged);
}

void MainWindow::setupMenuBar()
{
    // Menu Arquivo
    auto fileMenu = menuBar()->addMenu("&Arquivo");
    
    auto actionNew = fileMenu->addAction("&Novo Evento");
    actionNew->setShortcut(QKeySequence::New);
    actionNew->setStatusTip("Criar um novo evento");
    connect(actionNew, &QAction::triggered, this, &MainWindow::createEvent);
    
    fileMenu->addSeparator();
    
    auto actionRefresh = fileMenu->addAction("&Atualizar");
    actionRefresh->setShortcut(QKeySequence::Refresh);
    actionRefresh->setStatusTip("Atualizar todos os dados");
    connect(actionRefresh, &QAction::triggered, this, &MainWindow::refreshAll);
    
    fileMenu->addSeparator();
    
    auto actionExit = fileMenu->addAction("&Sair");
    actionExit->setShortcut(QKeySequence::Quit);
    actionExit->setStatusTip("Sair da aplicação");
    connect(actionExit, &QAction::triggered, this, &QWidget::close);
    
    // Menu Visualizar
    auto viewMenu = menuBar()->addMenu("&Visualizar");
    
    auto actionMonth = viewMenu->addAction("Visualização &Mensal");
    actionMonth->setShortcut(QKeySequence("Ctrl+M"));
    connect(actionMonth, &QAction::triggered, [this]() {
        // TODO: Implementar setViewMode no CalendarWidget
        // calendarWidget->setViewMode(CalendarWidget::MonthView);
    });
    
    auto actionWeek = viewMenu->addAction("Visualização &Semanal");
    actionWeek->setShortcut(QKeySequence("Ctrl+W"));
    connect(actionWeek, &QAction::triggered, [this]() {
        // TODO: Implementar setViewMode no CalendarWidget
        // calendarWidget->setViewMode(CalendarWidget::WeekView);
    });
    
    auto actionDay = viewMenu->addAction("Visualização &Diária");
    actionDay->setShortcut(QKeySequence("Ctrl+D"));
    connect(actionDay, &QAction::triggered, [this]() {
        // TODO: Implementar setViewMode no CalendarWidget
        // calendarWidget->setViewMode(CalendarWidget::DayView);
    });
    
    // Menu Ajuda
    auto helpMenu = menuBar()->addMenu("&Ajuda");
    
    auto actionAbout = helpMenu->addAction("&Sobre");
    connect(actionAbout, &QAction::triggered, [this]() {
        QMessageBox::about(this, "Sobre o Sistema de Agenda", 
            "<h3>Sistema de Agenda v3.0</h3>"
            "<p>Sistema completo de gerenciamento de agenda com interface gráfica moderna.</p>"
            "<p><b>Desenvolvido em:</b> C++17 + Qt6</p>"
            "<p><b>Funcionalidades:</b></p>"
            "<ul>"
            "<li>📅 Visualização de calendário (mês/semana/dia)</li>"
            "<li>🎯 Criação e gerenciamento de eventos</li>"
            "<li>👥 Gerenciamento de usuários</li>"
            "<li>🏷️ Categorização de eventos</li>"
            "<li>💾 Persistência em arquivos JSON</li>"
            "<li>🔄 Recorrência de eventos</li>"
            "</ul>"
            "<p><b>Projeto Acadêmico - POO 2024</b></p>");
    });
}

void MainWindow::setupStatusBar()
{
    statusBar()->showMessage("Pronto", 0);
    
    // Label para estatísticas (canto direito)
    statsLabel = new QLabel();
    statusBar()->addPermanentWidget(statsLabel);
    updateStatsLabel();
}

void MainWindow::refreshAll()
{
    refreshEventList();
    refreshUsersList();
    refreshCategoriesList();
    
    if (calendarWidget) {
        // Atualizar o calendário para refletir mudanças nos eventos
        calendarWidget->refresh();
    }
    
    updateStatsLabel();
    statusBar()->showMessage("Dados atualizados!", 2000);
}

void MainWindow::refreshEventList()
{
    eventsList->clear();
    
    if (!calendarService) {
        auto item = new QListWidgetItem("❌ Serviço não disponível");
        item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
        eventsList->addItem(item);
        return;
    }
    
    try {
        auto events = calendarService->getAllEvents();
        
        // Aplicar filtros de busca se houver
        QString searchText = searchBox ? searchBox->text().trimmed().toLower() : "";
        QString filterType = searchFilter ? searchFilter->currentData().toString() : "all";
        
        std::vector<const std::unique_ptr<Event>*> filteredEvents;
        
        for (const auto& event : events) {
            if (!event) continue; // Skip null events
            
            bool matches = true;
            
            // Se há texto de busca, aplicar filtro
            if (!searchText.isEmpty()) {
                matches = false;
                
                if (filterType == "all") {
                    // Buscar em todos os campos
                    if (QString::fromStdString(event->getTitle()).toLower().contains(searchText) ||
                        QString::fromStdString(event->getDescription()).toLower().contains(searchText)) {
                        matches = true;
                    }
                    
                    // Verificar categoria
                    if (!matches && event->getCategory()) {
                        if (QString::fromStdString(event->getCategory()->getName()).toLower().contains(searchText)) {
                            matches = true;
                        }
                    }
                    
                    // Verificar participantes
                    if (!matches) {
                        for (const auto& participant : event->getParticipants()) {
                            if (participant && QString::fromStdString(participant->getName()).toLower().contains(searchText)) {
                                matches = true;
                                break;
                            }
                        }
                    }
                    
                    // Verificar proprietário
                    if (!matches && event->getOwner()) {
                        if (QString::fromStdString(event->getOwner()->getName()).toLower().contains(searchText)) {
                            matches = true;
                        }
                    }
                }
                else if (filterType == "title") {
                    matches = QString::fromStdString(event->getTitle()).toLower().contains(searchText);
                }
                else if (filterType == "category") {
                    if (event->getCategory()) {
                        matches = QString::fromStdString(event->getCategory()->getName()).toLower().contains(searchText);
                    }
                }
                else if (filterType == "participants") {
                    for (const auto& participant : event->getParticipants()) {
                        if (participant && QString::fromStdString(participant->getName()).toLower().contains(searchText)) {
                            matches = true;
                            break;
                        }
                    }
                    // Incluir também o proprietário
                    if (!matches && event->getOwner()) {
                        matches = QString::fromStdString(event->getOwner()->getName()).toLower().contains(searchText);
                    }
                }
                else if (filterType == "date") {
                    // Para busca por data, converter para string e buscar
                    auto startTime = std::chrono::system_clock::to_time_t(event->getStartDateTime());
                    QDateTime startDateTime = QDateTime::fromSecsSinceEpoch(startTime);
                    QString dateStr = startDateTime.toString("dd/MM/yyyy");
                    matches = dateStr.contains(searchText);
                }
            }
            
            if (matches) {
                filteredEvents.push_back(&event);
            }
        }
        
        int eventIndex = 0;  // Contador para alternância de cores
        for (const auto& eventPtr : filteredEvents) {
            const auto& event = *eventPtr;
            auto item = new QListWidgetItem();
            
            QString itemText = QString("📅 %1")
                .arg(QString::fromStdString(event->getTitle()));
            
            // Safely access owner
            if (event->getOwner()) {
                itemText += QString("\n👤 %1").arg(QString::fromStdString(event->getOwner()->getName()));
            } else {
                itemText += "\n👤 (sem proprietário)";
            }
            
            // Safely access description
            itemText += QString("\n📝 %1").arg(QString::fromStdString(event->getDescription()));
            
            // Safely access category
            if (event->getCategory()) {
                itemText += QString("\n🏷️ %1").arg(QString::fromStdString(event->getCategory()->getName()));
            }
            
            // Mostrar participantes
            const auto& participants = event->getParticipants();
            if (!participants.empty()) {
                QStringList participantNames;
                for (const auto& participant : participants) {
                    if (participant) {
                        participantNames.append(QString::fromStdString(participant->getName()));
                    }
                }
                if (!participantNames.isEmpty()) {
                    itemText += QString("\n👥 Participantes: %1").arg(participantNames.join(", "));
                }
            }
            
            // Aplicar cores para melhor legibilidade - alternância mais visível
            if (eventIndex % 2 == 0) {
                // Eventos pares: fundo branco puro
                item->setBackground(QColor(255, 255, 255)); // Branco puro
                item->setForeground(QColor(33, 37, 41));     // Texto escuro
            } else {
                // Eventos ímpares: fundo azul muito claro para melhor contraste
                item->setBackground(QColor(230, 240, 255)); // Azul muito claro
                item->setForeground(QColor(33, 37, 41));     // Texto escuro
            }
            
            // Se há categoria, aplicar apenas uma transparência da cor como destaque
            if (event->getCategory()) {
                QColor categoryColor(QString::fromStdString(event->getCategory()->getColor()));
                if (categoryColor.isValid()) {
                    // Aplicar a cor de categoria como tooltip para destaque sutil
                    categoryColor.setAlpha(30);  // Transparência baixa para destaque sutil
                    
                    // Aplicar a cor de categoria como borda ou destaque
                    item->setToolTip(QString("Categoria: %1").arg(QString::fromStdString(event->getCategory()->getName())));
                }
            }
            
            item->setText(itemText);
            item->setData(Qt::UserRole, event->getId());
            eventsList->addItem(item);
            
            eventIndex++;  // Incrementar contador para próximo evento
        }
        
        if (filteredEvents.empty()) {
            QString message;
            if (!searchBox->text().trimmed().isEmpty()) {
                message = QString("� Nenhum evento encontrado para: '%1'\n\n"
                                "💡 Tente:\n"
                                "• Verificar a ortografia\n"
                                "• Usar termos mais genéricos\n"
                                "• Alterar o filtro de busca")
                           .arg(searchBox->text().trimmed());
            } else {
                message = "📅 Nenhum evento cadastrado\n\n"
                         "💡 Use o botão 'Criar Evento' ou\n"
                         "execute o CLI para adicionar eventos:\n"
                         "→ ./build/agenda_cli.exe";
            }
            
            auto item = new QListWidgetItem(message);
            item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
            item->setTextAlignment(Qt::AlignCenter);
            // Aplicar cores explícitas para garantir legibilidade
            item->setBackground(QColor(255, 255, 255)); // Fundo branco
            item->setForeground(QColor(33, 37, 41));     // Texto escuro
            eventsList->addItem(item);
        }
        
    } catch (const std::exception& e) {
        auto item = new QListWidgetItem(QString("❌ Erro ao carregar eventos:\n%1").arg(e.what()));
        item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
        // Aplicar cores explícitas para garantir legibilidade
        item->setBackground(QColor(255, 255, 255)); // Fundo branco
        item->setForeground(QColor(220, 53, 69));    // Texto vermelho para erro
        eventsList->addItem(item);
    }
}

void MainWindow::refreshUsersList()
{
    usersList->clear();
    
    if (!calendarService) return;
    
    try {
        // Cast para CalendarService concreto para acessar métodos específicos
        auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
        if (!concreteService) return;
        
        auto users = concreteService->getAllUsers();
        
        int userIndex = 0;  // Contador para alternância de cores
        for (const auto& user : users) {
            auto item = new QListWidgetItem();
            item->setText(QString("👤 %1\n📧 %2")
                .arg(QString::fromStdString(user->getName()))
                .arg(QString::fromStdString(user->getEmail())));
            item->setData(Qt::UserRole, user->getId());
            
            // Aplicar alternância de cores igual aos eventos
            if (userIndex % 2 == 0) {
                // Usuários pares: fundo branco puro
                item->setBackground(QColor(255, 255, 255)); // Branco puro
                item->setForeground(QColor(33, 37, 41));     // Texto escuro
            } else {
                // Usuários ímpares: fundo azul muito claro
                item->setBackground(QColor(230, 240, 255)); // Azul muito claro
                item->setForeground(QColor(33, 37, 41));     // Texto escuro
            }
            
            usersList->addItem(item);
            userIndex++;  // Incrementar contador para próximo usuário
        }
        
        if (users.empty()) {
            auto item = new QListWidgetItem("👤 Nenhum usuário\n\n💡 Crie um usuário primeiro!");
            item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
            item->setTextAlignment(Qt::AlignCenter);
            // Aplicar cores explícitas para garantir legibilidade
            item->setBackground(QColor(255, 255, 255)); // Fundo branco
            item->setForeground(QColor(33, 37, 41));     // Texto escuro
            usersList->addItem(item);
        }
        
    } catch (const std::exception&) {
        auto item = new QListWidgetItem("❌ Erro ao carregar usuários");
        item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
        // Aplicar cores explícitas para garantir legibilidade
        item->setBackground(QColor(255, 255, 255)); // Fundo branco
        item->setForeground(QColor(220, 53, 69));    // Texto vermelho para erro
        usersList->addItem(item);
    }
}

void MainWindow::refreshCategoriesList()
{
    categoriesList->clear();
    
    if (!calendarService) return;
    
    try {
        // Cast para CalendarService concreto
        auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
        if (!concreteService) return;
        
        auto categories = concreteService->getAllCategories();
        
        int categoryIndex = 0;  // Contador para alternância de cores
        for (const auto& category : categories) {
            auto item = new QListWidgetItem();
            
            // Obter cor da categoria para usar como fundo
            QColor categoryColor(QString::fromStdString(category->getColor()));
            
            // Exibir apenas o nome da categoria
            item->setText(QString("🏷️ %1").arg(QString::fromStdString(category->getName())));
            item->setData(Qt::UserRole, category->getId());
            
            // Usar a cor da própria categoria como fundo
            if (categoryColor.isValid()) {
                // Usar a cor da categoria como fundo
                item->setBackground(categoryColor);
                
                // Calcular se o texto deve ser branco ou preto baseado na luminosidade da cor
                // Fórmula para calcular luminância: (0.299*R + 0.587*G + 0.114*B)
                double luminance = (0.299 * categoryColor.red() + 0.587 * categoryColor.green() + 0.114 * categoryColor.blue()) / 255.0;
                
                if (luminance > 0.5) {
                    // Cor clara - usar texto escuro
                    item->setForeground(QColor(33, 37, 41));
                } else {
                    // Cor escura - usar texto claro
                    item->setForeground(QColor(255, 255, 255));
                }
                
                // Tooltip com informações da categoria
                QString colorDisplay = categoryColor.name().toUpper();
                item->setToolTip(QString("Categoria: %1\nCor: %2\n\n● Esta cor aparecerá nos eventos desta categoria")
                    .arg(QString::fromStdString(category->getName()), colorDisplay));
            } else {
                // Fallback caso a cor seja inválida - usar padrão alternado  
                if (categoryIndex % 2 == 0) {
                    // Categorias pares: fundo branco puro
                    item->setBackground(QColor(255, 255, 255)); // Branco puro
                    item->setForeground(QColor(33, 37, 41));     // Texto escuro
                } else {
                    // Categorias ímpares: fundo azul muito claro
                    item->setBackground(QColor(230, 240, 255)); // Azul muito claro
                    item->setForeground(QColor(33, 37, 41));     // Texto escuro
                }
            }
            
            // Adicionar tooltip com informações da categoria
            if (categoryColor.isValid()) {
                QString colorDisplay = categoryColor.name().toUpper();
                item->setToolTip(QString("Categoria: %1\nCor: %2\n\n● Esta cor aparecerá nos eventos desta categoria")
                    .arg(QString::fromStdString(category->getName()), colorDisplay));
            }
            
            categoriesList->addItem(item);
            categoryIndex++;  // Incrementar contador para próxima categoria
        }
        
        if (categories.empty()) {
            auto item = new QListWidgetItem("🏷️ Nenhuma categoria\n\n💡 Crie categorias para organizar!");
            item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
            item->setTextAlignment(Qt::AlignCenter);
            // Aplicar cores explícitas para garantir legibilidade
            item->setBackground(QColor(255, 255, 255)); // Fundo branco
            item->setForeground(QColor(33, 37, 41));     // Texto escuro
            categoriesList->addItem(item);
        }
        
    } catch (const std::exception&) {
        auto item = new QListWidgetItem("❌ Erro ao carregar categorias");
        item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
        // Aplicar cores explícitas para garantir legibilidade
        item->setBackground(QColor(255, 255, 255)); // Fundo branco
        item->setForeground(QColor(220, 53, 69));    // Texto vermelho para erro
        categoriesList->addItem(item);
    }
}

void MainWindow::updateStatsLabel()
{
    if (!calendarService) {
        statsLabel->setText("Sistema não inicializado");
        return;
    }
    
    try {
        // Cast para CalendarService concreto
        auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
        if (!concreteService) {
            statsLabel->setText("Serviço indisponível");
            return;
        }
        
        auto users = concreteService->getAllUsers();
        auto categories = concreteService->getAllCategories();
        auto events = calendarService->getAllEvents();
        
        statsLabel->setText(QString("👥 %1 usuários | 🏷️ %2 categorias | 📅 %3 eventos")
            .arg(users.size())
            .arg(categories.size())
            .arg(events.size()));
            
    } catch (const std::exception&) {
        statsLabel->setText("Estatísticas indisponíveis");
    }
}

// === SLOTS DE AÇÃO ===

void MainWindow::createEvent()
{
    if (!calendarService) {
        QMessageBox::warning(this, "Erro", "Serviço de calendário não disponível.");
        return;
    }
    
    // Verificar se há usuários cadastrados
    auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
    if (!concreteService) {
        QMessageBox::warning(this, "Erro", "Erro interno do serviço.");
        return;
    }
    
    auto users = concreteService->getAllUsers();
    if (users.empty()) {
        QMessageBox::information(this, "Criar Evento", 
            "⚠️ <b>Nenhum usuário cadastrado!</b><br><br>"
            "Para criar eventos, primeiro é necessário criar pelo menos um usuário.<br><br>"
            "Use o botão '👤 Criar Usuário' para começar.");
        return;
    }
    
    EventFormDialog dialog(calendarService, this);
    
    if (dialog.exec() == QDialog::Accepted) {
        // Dados validados pelo dialog
        QString title = dialog.getTitle();
        QString description = dialog.getDescription();
        QDateTime startDateTime = dialog.getStartDateTime();
        QDateTime endDateTime = dialog.getEndDateTime();
        int categoryId = dialog.getSelectedCategoryId();  // Obter categoria selecionada
        int recurrenceType = dialog.getSelectedRecurrenceType();  // Obter tipo de recorrência
        std::vector<int> participantIds = dialog.getSelectedParticipantIds();
        
        try {
            // Validar se há participantes selecionados
            if (participantIds.empty()) {
                QMessageBox::warning(this, "Participantes", 
                    "⚠️ É necessário adicionar pelo menos um participante ao evento.");
                return;
            }
            
            // O primeiro participante será o proprietário
            int ownerId = participantIds[0];
            
            // Encontrar o usuário proprietário
            std::shared_ptr<User> owner = nullptr;
            for (const auto& user : users) {
                if (user && user->getId() == ownerId) {
                    owner = user;
                    break;
                }
            }
            
            if (!owner) {
                QMessageBox::warning(this, "Erro", "Usuário proprietário não encontrado.");
                return;
            }
            
            // Converter QDateTime para std::chrono::system_clock::time_point
            auto startTimePoint = std::chrono::system_clock::from_time_t(startDateTime.toSecsSinceEpoch());
            auto endTimePoint = std::chrono::system_clock::from_time_t(endDateTime.toSecsSinceEpoch());
            
            // Cast para CalendarService concreto para acessar createEventDetailed
            auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
            if (!concreteService) {
                QMessageBox::warning(this, "Erro", "Erro interno do serviço.");
                return;
            }
            
            // Criar evento usando createEventDetailed com categoria
            int eventId = concreteService->createEventDetailed(
                title.toStdString(),
                description.toStdString(),
                startTimePoint,
                endTimePoint,
                ownerId,
                categoryId == -1 ? 0 : categoryId  // 0 se nenhuma categoria, senão usar ID selecionado
            );
            
            if (eventId > 0) {
                // Buscar o evento recém-criado para adicionar participantes
                auto events = concreteService->getAllEvents();
                std::unique_ptr<Event>* createdEvent = nullptr;
                for (auto& event : events) {
                    if (event && event->getId() == eventId) {
                        createdEvent = &event;
                        break;
                    }
                }
                
                if (createdEvent && *createdEvent) {
                    // Adicionar todos os participantes (incluindo owner como participante)
                    auto users = concreteService->getAllUsers();
                    for (int participantId : participantIds) {
                        for (const auto& user : users) {
                            if (user && user->getId() == participantId) {
                                (*createdEvent)->addParticipant(user);
                                break;
                            }
                        }
                    }
                    
                    // Salvar evento atualizado com participantes
                    concreteService->updateEvent(**createdEvent);
                    
                    // Aplicar recorrência se selecionada
                    if (recurrenceType > 0) {
                        std::unique_ptr<Recurrence> recurrence = nullptr;
                        
                        switch (recurrenceType) {
                            case 1: // Diária
                                recurrence = std::make_unique<DailyRecurrence>(1);
                                break;
                            case 2: // Semanal
                                recurrence = std::make_unique<WeeklyRecurrence>(1);
                                break;
                            case 3: // Mensal
                                recurrence = std::make_unique<MonthlyRecurrence>(1);
                                break;
                        }
                        
                        if (recurrence) {
                            (*createdEvent)->setRecurrence(std::move(recurrence));
                            concreteService->updateEvent(**createdEvent);
                        }
                    }
                }
                
                QMessageBox::information(this, "Sucesso", 
                    QString("✅ <b>Evento criado com sucesso!</b><br><br>"
                           "📅 <b>%1</b><br>"
                           "📝 %2<br>"
                           "⏰ %3 às %4<br>"
                           "👤 %5<br>"
                           "👥 %6 participante(s)<br>"
                           "🔄 %7")
                    .arg(title)
                    .arg(description.isEmpty() ? "(sem descrição)" : description)
                    .arg(startDateTime.toString("dd/MM/yyyy hh:mm"))
                    .arg(endDateTime.toString("dd/MM/yyyy hh:mm"))
                    .arg(QString::fromStdString(owner->getName()))
                    .arg(participantIds.size())
                    .arg(recurrenceType == 0 ? "Evento único" : 
                         recurrenceType == 1 ? "Recorrência diária" :
                         recurrenceType == 2 ? "Recorrência semanal" :
                         recurrenceType == 3 ? "Recorrência mensal" : "Desconhecida"));
                
                // Atualizar interface
                refreshAll();
            } else {
                QMessageBox::warning(this, "Erro", "Falha ao salvar o evento.");
            }
            
        } catch (const std::exception& e) {
            QMessageBox::critical(this, "Erro", 
                QString("❌ <b>Erro ao criar evento:</b><br><br>%1").arg(e.what()));
        }
    }
}

void MainWindow::editEvent()
{
    auto currentItem = eventsList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "Editar Evento", "Selecione um evento para editar.");
        return;
    }
    
    // Obter ID do evento selecionado
    int eventId = currentItem->data(Qt::UserRole).toInt();
    
    if (!calendarService) {
        QMessageBox::warning(this, "Erro", "Serviço de calendário não disponível.");
        return;
    }
    
    // Cast para CalendarService concreto para acessar métodos específicos
    auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
    if (!concreteService) {
        QMessageBox::warning(this, "Erro", "Tipo de serviço de calendário inválido.");
        return;
    }
    
    try {
        // Buscar o evento pelos dados atuais
        auto events = calendarService->getAllEvents();
        auto eventIt = std::find_if(events.begin(), events.end(),
            [eventId](const auto& event) { return event && event->getId() == eventId; });
        
        if (eventIt == events.end()) {
            QMessageBox::warning(this, "Erro", "Evento não encontrado.");
            return;
        }
        
        auto& event = *eventIt;
        
        // Criar dialog pré-preenchido
        EventFormDialog dialog(calendarService, this);
        dialog.setWindowTitle("✏️ Editar Evento");
        
        // Pré-preencher os campos com dados do evento
        dialog.setTitle(QString::fromStdString(event->getTitle()));
        dialog.setDescription(QString::fromStdString(event->getDescription()));
        
        // Converter std::chrono para QDateTime
        auto startTime = std::chrono::system_clock::to_time_t(event->getStartDateTime());
        auto endTime = std::chrono::system_clock::to_time_t(event->getEndDateTime());
        
        QDateTime startQt = QDateTime::fromSecsSinceEpoch(startTime);
        QDateTime endQt = QDateTime::fromSecsSinceEpoch(endTime);
        
        dialog.setStartDateTime(startQt);
        dialog.setEndDateTime(endQt);
        
        // Pré-preencher categoria se houver
        if (event->getCategory()) {
            dialog.setCategoryId(event->getCategory()->getId());
        }
        
        // Pré-preencher participantes
        const auto& participants = event->getParticipants();
        std::vector<int> participantIds;
        for (const auto& participant : participants) {
            if (participant) {
                participantIds.push_back(participant->getId());
            }
        }
        if (!participantIds.empty()) {
            dialog.setParticipants(participantIds);
        }

        // Pré-preencher recorrência se houver
        if (event->hasRecurrence()) {
            auto rec = event->getRecurrence();
            int recTypeInt = 0;
            if (rec) {
                switch (rec->getType()) {
                    case RecurrenceType::DAILY: recTypeInt = 1; break;
                    case RecurrenceType::WEEKLY: recTypeInt = 2; break;
                    case RecurrenceType::MONTHLY: recTypeInt = 3; break;
                    default: recTypeInt = 0; break;
                }
            }
            dialog.setRecurrenceType(recTypeInt);
        }
        
        if (dialog.exec() == QDialog::Accepted) {
            // Atualizar o evento com os novos dados
            event->setTitle(dialog.getTitle().toStdString());
            event->setDescription(dialog.getDescription().toStdString());
            
            // Converter QDateTime para std::chrono
            auto newStartTime = std::chrono::system_clock::from_time_t(
                dialog.getStartDateTime().toSecsSinceEpoch());
            auto newEndTime = std::chrono::system_clock::from_time_t(
                dialog.getEndDateTime().toSecsSinceEpoch());
            
            event->setDateTimeRange(newStartTime, newEndTime);
            
            // Atualizar categoria se selecionada
            int selectedCategoryId = dialog.getSelectedCategoryId();
            if (selectedCategoryId != -1) {
                // Buscar categoria pelo ID e associar ao evento
                auto categories = concreteService->getAllCategories();
                for (const auto& category : categories) {
                    if (category && category->getId() == selectedCategoryId) {
                        event->setCategory(category);
                        break;
                    }
                }
            } else {
                // Remove categoria se "Nenhuma categoria" foi selecionado
                event->setCategory(nullptr);
            }
            
            // Atualizar participantes
            std::vector<int> newParticipantIds = dialog.getSelectedParticipantIds();
            if (!newParticipantIds.empty()) {
                // Limpar participantes atuais
                event->clearParticipants();
                
                // Buscar usuários e adicionar como participantes
                auto users = concreteService->getAllUsers();
                for (int participantId : newParticipantIds) {
                    for (const auto& user : users) {
                        if (user && user->getId() == participantId) {
                            event->addParticipant(user);
                            break;
                        }
                    }
                }
                
                // Garantir que o primeiro participante seja o owner
                if (!newParticipantIds.empty()) {
                    for (const auto& user : users) {
                        if (user && user->getId() == newParticipantIds[0]) {
                            event->setOwner(user);
                            break;
                        }
                    }
                }
            }
            
            // Atualizar recorrência conforme selecionado no diálogo
            int selectedRecurrenceType = dialog.getSelectedRecurrenceType();
            if (selectedRecurrenceType == 0) {
                // remover recorrência
                event->setRecurrence(nullptr);
            } else {
                std::unique_ptr<Recurrence> newRecurrence = nullptr;
                switch (selectedRecurrenceType) {
                    case 1:
                        newRecurrence = std::make_unique<DailyRecurrence>(1);
                        break;
                    case 2:
                        newRecurrence = std::make_unique<WeeklyRecurrence>(1);
                        break;
                    case 3:
                        newRecurrence = std::make_unique<MonthlyRecurrence>(1);
                        break;
                    default:
                        break;
                }

                if (newRecurrence) {
                    event->setRecurrence(std::move(newRecurrence));
                }
            }
            // Salvar alterações
            if (concreteService->updateEvent(*event)) {
                QMessageBox::information(this, "✅ Sucesso", 
                    "Evento atualizado com sucesso!");
                refreshEventList(); // Recarregar lista
            } else {
                QMessageBox::critical(this, "❌ Erro", 
                    "Falha ao atualizar o evento. Verifique os dados e tente novamente.");
            }
        }
        
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erro", 
            QString("❌ <b>Erro ao carregar evento:</b><br><br>%1").arg(e.what()));
    }
}

void MainWindow::deleteEvent()
{
    auto currentItem = eventsList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "Excluir Evento", "Selecione um evento para excluir.");
        return;
    }
    
    // Obter ID do evento selecionado
    int eventId = currentItem->data(Qt::UserRole).toInt();
    
    if (!calendarService) {
        QMessageBox::warning(this, "Erro", "Serviço de calendário não disponível.");
        return;
    }
    
    // Cast para CalendarService concreto para acessar métodos específicos
    auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
    if (!concreteService) {
        QMessageBox::warning(this, "Erro", "Tipo de serviço de calendário inválido.");
        return;
    }
    
    try {
        // Buscar o evento pelos dados atuais
        auto events = calendarService->getAllEvents();
        auto eventIt = std::find_if(events.begin(), events.end(),
            [eventId](const auto& event) { return event && event->getId() == eventId; });
        
        if (eventIt == events.end()) {
            QMessageBox::warning(this, "Erro", "Evento não encontrado.");
            return;
        }
        
        auto& event = *eventIt;
        
        // Confirmação de exclusão
        QString eventTitle = QString::fromStdString(event->getTitle());
        QMessageBox::StandardButton reply = QMessageBox::question(this, 
            "Confirmar Exclusão", 
            QString("🗑️ <b>Tem certeza que deseja excluir este evento?</b><br><br>"
                   "📅 <b>%1</b><br><br>"
                   "<i>Esta ação não pode ser desfeita.</i>").arg(eventTitle),
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No);
        
        if (reply == QMessageBox::Yes) {
            // Excluir o evento
            if (concreteService->deleteEvent(eventId)) {
                QMessageBox::information(this, "✅ Sucesso", 
                    QString("Evento '%1' foi excluído com sucesso!").arg(eventTitle));
                refreshAll(); // Recarregar todas as listas
            } else {
                QMessageBox::critical(this, "❌ Erro", 
                    "Falha ao excluir o evento. Tente novamente.");
            }
        }
        
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erro", 
            QString("❌ <b>Erro ao excluir evento:</b><br><br>%1").arg(e.what()));
    }
}

void MainWindow::createUser()
{
    bool ok;
    QString name = QInputDialog::getText(this, "Criar Usuário", 
        "Nome completo do usuário:", QLineEdit::Normal, "", &ok);
    if (!ok || name.trimmed().isEmpty()) return;
    
    QString email = QInputDialog::getText(this, "Criar Usuário", 
        "Email do usuário:", QLineEdit::Normal, "", &ok);
    if (!ok || email.trimmed().isEmpty()) return;
    
    if (!calendarService) {
        QMessageBox::critical(this, "Erro", "Serviço de calendário não disponível.");
        return;
    }
    
    try {
        // Cast para CalendarService concreto
        auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
        if (!concreteService) {
            QMessageBox::critical(this, "Erro", "Serviço não disponível.");
            return;
        }
        
        concreteService->createUser(name.trimmed().toStdString(), email.trimmed().toStdString());
        refreshAll();
        statusBar()->showMessage(QString("Usuário '%1' criado com sucesso!").arg(name), 5000);
        QMessageBox::information(this, "Sucesso", 
            QString("✅ Usuário '%1' criado com sucesso!").arg(name));
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erro", 
            QString("❌ Erro ao criar usuário:\n%1").arg(e.what()));
    }
}

void MainWindow::createCategory()
{
    bool ok;
    QString name = QInputDialog::getText(this, "Criar Categoria", 
        "Nome da categoria:", QLineEdit::Normal, "", &ok);
    if (!ok || name.trimmed().isEmpty()) return;
    
    // Gerar cor automática única
    QString color = generateUniqueColor();
    
    if (!calendarService) {
        QMessageBox::critical(this, "Erro", "Serviço de calendário não disponível.");
        return;
    }
    
    try {
        // Cast para CalendarService concreto
        auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
        if (!concreteService) {
            QMessageBox::critical(this, "Erro", "Serviço não disponível.");
            return;
        }
        
        concreteService->createCategory(name.trimmed().toStdString(), color.trimmed().toStdString());
        refreshAll();
        statusBar()->showMessage(QString("Categoria '%1' criada com cor %2!").arg(name, color), 5000);
        QMessageBox::information(this, "Sucesso", 
            QString("✅ Categoria '%1' criada com sucesso!\n🎨 Cor: %2").arg(name, color));
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erro", 
            QString("❌ Erro ao criar categoria:\n%1").arg(e.what()));
    }
}

void MainWindow::onNewEvent()
{
    createEvent();
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, "Sobre a Agenda", 
        "<h3>📅 Sistema de Agenda</h3>"
        "<p><b>Versão:</b> 3.0.0</p>"
        "<p><b>Desenvolvido em:</b> C++17 + Qt6</p>"
        "<p><b>Funcionalidades:</b></p>"
        "<ul>"
        "<li>📅 Visualização de calendário (mês/semana/dia)</li>"
        "<li>🎯 Criação e gerenciamento de eventos</li>"
        "<li>👥 Gerenciamento de usuários</li>"
        "<li>🏷️ Categorização de eventos</li>"
        "<li>💾 Persistência em arquivos JSON</li>"
        "<li>🔄 Recorrência de eventos</li>"
        "</ul>"
        "<p><b>Projeto Acadêmico - POO 2024</b></p>");
}

// === MÉTODOS DE EDIÇÃO E EXCLUSÃO ===

void MainWindow::editUser()
{
    auto currentItem = usersList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "Editar Usuário", "Selecione um usuário para editar.");
        return;
    }
    
    int userId = currentItem->data(Qt::UserRole).toInt();
    
    // Cast para CalendarService concreto
    auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
    if (!concreteService) {
        QMessageBox::critical(this, "Erro", "Serviço não disponível.");
        return;
    }
    
    try {
        auto users = concreteService->getAllUsers();
        std::shared_ptr<User> userToEdit = nullptr;
        
        for (const auto& user : users) {
            if (user && user->getId() == userId) {
                userToEdit = user;
                break;
            }
        }
        
        if (!userToEdit) {
            QMessageBox::warning(this, "Erro", "Usuário não encontrado.");
            return;
        }
        
        // Dialog para editar usuário
        bool ok;
        QString currentName = QString::fromStdString(userToEdit->getName());
        QString currentEmail = QString::fromStdString(userToEdit->getEmail());
        
        QString name = QInputDialog::getText(this, "Editar Usuário", 
            QString("📝 <b>Editar Nome</b><br><br>Nome atual: %1<br><br>Novo nome:").arg(currentName), 
            QLineEdit::Normal, currentName, &ok);
        
        if (!ok || name.trimmed().isEmpty()) return;
        
        QString email = QInputDialog::getText(this, "Editar Usuário", 
            QString("📧 <b>Editar Email</b><br><br>Email atual: %1<br><br>Novo email:").arg(currentEmail), 
            QLineEdit::Normal, currentEmail, &ok);
        
        if (!ok || email.trimmed().isEmpty()) return;
        
        // Verificar se houve mudanças
        if (name.trimmed() == currentName && email.trimmed() == currentEmail) {
            QMessageBox::information(this, "Nenhuma Alteração", 
                "Nenhuma alteração foi feita no usuário.");
            return;
        }
        
        // Estratégia: Criar novo usuário com dados atualizados
        int newUserId = concreteService->createUser(name.trimmed().toStdString(), email.trimmed().toStdString());
        
        if (newUserId > 0) {
            // Buscar o novo usuário criado
            auto newUsers = concreteService->getAllUsers();
            std::shared_ptr<User> newUser = nullptr;
            for (const auto& user : newUsers) {
                if (user && user->getId() == newUserId) {
                    newUser = user;
                    break;
                }
            }
            
            if (newUser) {
                // Atualizar todos os eventos que referenciam o usuário antigo
                auto allEvents = concreteService->getAllEvents();
                bool eventsUpdated = false;
                
                for (auto& event : allEvents) {
                    if (!event) continue;
                    
                    bool eventNeedsUpdate = false;
                    
                    // Verificar se é owner
                    if (event->getOwner() && event->getOwner()->getId() == userId) {
                        event->setOwner(newUser);
                        eventNeedsUpdate = true;
                    }
                    
                    // Verificar se é participante
                    if (event->hasParticipant(userId)) {
                        event->removeParticipant(userId);
                        event->addParticipant(newUser);
                        eventNeedsUpdate = true;
                    }
                    
                    if (eventNeedsUpdate) {
                        concreteService->updateEvent(*event);
                        eventsUpdated = true;
                    }
                }
                
                // Remover usuário antigo
                if (concreteService->deleteUser(userId)) {
                    QMessageBox::information(this, "✅ Sucesso", 
                        QString("Usuário atualizado com sucesso!<br><br>"
                               "📝 <b>Nome:</b> %1 → %2<br>"
                               "📧 <b>Email:</b> %3 → %4<br><br>"
                               "%5")
                               .arg(currentName).arg(name)
                               .arg(currentEmail).arg(email)
                               .arg(eventsUpdated ? "� Eventos associados foram atualizados." : ""));
                    refreshAll();
                } else {
                    QMessageBox::warning(this, "⚠️ Aviso", 
                        "Usuário foi criado com novos dados, mas não foi possível remover o antigo.");
                    refreshAll();
                }
            } else {
                QMessageBox::critical(this, "❌ Erro", 
                    "Falha ao encontrar usuário recém-criado.");
            }
        } else {
            QMessageBox::critical(this, "❌ Erro", 
                "Falha ao criar usuário com dados atualizados.");
        }
        
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erro", 
            QString("❌ Erro ao editar usuário:\n%1").arg(e.what()));
    }
}

void MainWindow::deleteUser()
{
    auto currentItem = usersList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "Excluir Usuário", "Selecione um usuário para excluir.");
        return;
    }
    
    // Obter ID do usuário selecionado
    int userId = currentItem->data(Qt::UserRole).toInt();
    
    if (!calendarService) {
        QMessageBox::warning(this, "Erro", "Serviço de calendário não disponível.");
        return;
    }
    
    // Cast para CalendarService concreto para acessar métodos específicos
    auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
    if (!concreteService) {
        QMessageBox::warning(this, "Erro", "Tipo de serviço de calendário inválido.");
        return;
    }
    
    try {
        // Buscar o usuário pelos dados atuais
        auto users = concreteService->getAllUsers();
        auto userIt = std::find_if(users.begin(), users.end(),
            [userId](const auto& user) { return user && user->getId() == userId; });
        
        if (userIt == users.end()) {
            QMessageBox::warning(this, "Erro", "Usuário não encontrado.");
            return;
        }
        
        auto& user = *userIt;
        QString userName = QString::fromStdString(user->getName());
        
        // Verificar eventos que serão afetados
        auto allEvents = concreteService->getAllEvents();
        std::vector<std::unique_ptr<Event>*> eventsToDelete;
        std::vector<std::unique_ptr<Event>*> eventsToUpdate;
        
        for (auto& event : allEvents) {
            if (!event) continue;
            
            // Verificar se o usuário é participante
            if (event->hasParticipant(userId)) {
                if (event->getParticipantCount() == 1) {
                    // Único participante - evento será excluído
                    eventsToDelete.push_back(&event);
                } else {
                    // Múltiplos participantes - usuário será removido
                    eventsToUpdate.push_back(&event);
                }
            }
        }
        
        // Confirmação de exclusão com detalhes
        QString confirmMessage = QString("🗑️ <b>Tem certeza que deseja excluir o usuário '%1'?</b><br><br>").arg(userName);
        
        if (!eventsToDelete.empty()) {
            confirmMessage += QString("📅 <b>%1 evento(s) será(ão) EXCLUÍDO(S)</b> (usuário é único participante)<br>").arg(eventsToDelete.size());
        }
        
        if (!eventsToUpdate.empty()) {
            confirmMessage += QString("✏️ <b>%1 evento(s) será(ão) ATUALIZADO(S)</b> (usuário removido dos participantes)<br>").arg(eventsToUpdate.size());
        }
        
        confirmMessage += "<br><i>Esta ação não pode ser desfeita.</i>";
        
        QMessageBox::StandardButton reply = QMessageBox::question(this, 
            "Confirmar Exclusão", confirmMessage,
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No);
        
        if (reply == QMessageBox::Yes) {
            // 1. Excluir eventos onde é único participante
            for (auto& eventPtr : eventsToDelete) {
                concreteService->deleteEvent((*eventPtr)->getId());
            }
            
            // 2. Remover usuário dos eventos onde há outros participantes
            for (auto& eventPtr : eventsToUpdate) {
                // Se o usuário era o owner, trocar para o primeiro participante restante ANTES de remover
                if ((*eventPtr)->getOwner() && (*eventPtr)->getOwner()->getId() == userId) {
                    const auto& participants = (*eventPtr)->getParticipants();
                    // Encontrar um participante que não seja o usuário a ser removido
                    for (const auto& participant : participants) {
                        if (participant && participant->getId() != userId) {
                            (*eventPtr)->setOwner(participant);
                            break;
                        }
                    }
                }
                
                // Agora remover o usuário dos participantes
                (*eventPtr)->removeParticipant(userId);
                
                concreteService->updateEvent(**eventPtr);
            }
            
            // 3. Excluir o usuário
            if (concreteService->deleteUser(userId)) {
                QMessageBox::information(this, "✅ Sucesso", 
                    QString("Usuário '%1' foi excluído com sucesso!<br><br>"
                           "� <b>Resumo:</b><br>"
                           "• %2 evento(s) excluído(s)<br>"
                           "• %3 evento(s) atualizado(s)")
                           .arg(userName)
                           .arg(eventsToDelete.size())
                           .arg(eventsToUpdate.size()));
                refreshAll(); // Recarregar todas as listas
            } else {
                QMessageBox::critical(this, "❌ Erro", 
                    "Falha ao excluir o usuário. Tente novamente.");
            }
        }
        
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erro", 
            QString("❌ <b>Erro ao excluir usuário:</b><br><br>%1").arg(e.what()));
    }
}

void MainWindow::editCategory()
{
    auto currentItem = categoriesList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "Editar Categoria", "Selecione uma categoria para editar.");
        return;
    }
    
    int categoryId = currentItem->data(Qt::UserRole).toInt();
    
    // Cast para CalendarService concreto
    auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
    if (!concreteService) {
        QMessageBox::critical(this, "Erro", "Serviço não disponível.");
        return;
    }
    
    try {
        auto categories = concreteService->getAllCategories();
        std::shared_ptr<Category> categoryToEdit = nullptr;
        
        for (const auto& category : categories) {
            if (category && category->getId() == categoryId) {
                categoryToEdit = category;
                break;
            }
        }
        
        if (!categoryToEdit) {
            QMessageBox::warning(this, "Erro", "Categoria não encontrada.");
            return;
        }
        
        // Dialog para editar categoria
        bool ok;
        QString currentName = QString::fromStdString(categoryToEdit->getName());
        QString currentColor = QString::fromStdString(categoryToEdit->getColor());
        
        QString name = QInputDialog::getText(this, "Editar Categoria", 
            QString("🏷️ <b>Editar Nome</b><br><br>Nome atual: %1<br><br>Novo nome:").arg(currentName), 
            QLineEdit::Normal, currentName, &ok);
        
        if (!ok || name.trimmed().isEmpty()) return;
        
        QString color = QInputDialog::getText(this, "Editar Categoria", 
            QString("🎨 <b>Editar Cor</b><br><br>Cor atual: %1<br><br>Nova cor (ex: #FF0000, #3498db):").arg(currentColor), 
            QLineEdit::Normal, currentColor, &ok);
        
        if (!ok || color.trimmed().isEmpty()) return;
        
        // Verificar se houve mudanças
        if (name.trimmed() == currentName && color.trimmed() == currentColor) {
            QMessageBox::information(this, "Nenhuma Alteração", 
                "Nenhuma alteração foi feita na categoria.");
            return;
        }
        
        // Validar formato da cor
        if (!color.startsWith("#") || color.length() != 7) {
            QMessageBox::warning(this, "Cor Inválida", 
                "🎨 A cor deve estar no formato hexadecimal: #RRGGBB<br><br>"
                "Exemplos: #FF0000 (vermelho), #00FF00 (verde), #0000FF (azul)");
            return;
        }
        
        // Estratégia: Criar nova categoria com dados atualizados
        int newCategoryId = concreteService->createCategory(name.trimmed().toStdString(), color.trimmed().toStdString());
        
        if (newCategoryId > 0) {
            // Buscar a nova categoria criada
            auto newCategories = concreteService->getAllCategories();
            std::shared_ptr<Category> newCategory = nullptr;
            for (const auto& category : newCategories) {
                if (category && category->getId() == newCategoryId) {
                    newCategory = category;
                    break;
                }
            }
            
            if (newCategory) {
                // Atualizar todos os eventos que referenciam a categoria antiga
                auto allEvents = concreteService->getAllEvents();
                bool eventsUpdated = false;
                
                for (auto& event : allEvents) {
                    if (!event) continue;
                    
                    if (event->getCategory() && event->getCategory()->getId() == categoryId) {
                        event->setCategory(newCategory);
                        concreteService->updateEvent(*event);
                        eventsUpdated = true;
                    }
                }
                
                // Remover categoria antiga
                if (concreteService->deleteCategory(categoryId)) {
                    QMessageBox::information(this, "✅ Sucesso", 
                        QString("Categoria atualizada com sucesso!<br><br>"
                               "🏷️ <b>Nome:</b> %1 → %2<br>"
                               "🎨 <b>Cor:</b> %3 → %4<br><br>"
                               "%5")
                               .arg(currentName).arg(name)
                               .arg(currentColor).arg(color)
                               .arg(eventsUpdated ? "📅 Eventos associados foram atualizados." : ""));
                    refreshAll();
                } else {
                    QMessageBox::warning(this, "⚠️ Aviso", 
                        "Categoria foi criada com novos dados, mas não foi possível remover a antiga.");
                    refreshAll();
                }
            } else {
                QMessageBox::critical(this, "❌ Erro", 
                    "Falha ao encontrar categoria recém-criada.");
            }
        } else {
            QMessageBox::critical(this, "❌ Erro", 
                "Falha ao criar categoria com dados atualizados.");
        }
        
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erro", 
            QString("❌ Erro ao editar categoria:\n%1").arg(e.what()));
    }
}

void MainWindow::deleteCategory()
{
    auto currentItem = categoriesList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "Excluir Categoria", "Selecione uma categoria para excluir.");
        return;
    }
    
    // Obter ID da categoria selecionada
    int categoryId = currentItem->data(Qt::UserRole).toInt();
    
    if (!calendarService) {
        QMessageBox::warning(this, "Erro", "Serviço de calendário não disponível.");
        return;
    }
    
    // Cast para CalendarService concreto para acessar métodos específicos
    auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
    if (!concreteService) {
        QMessageBox::warning(this, "Erro", "Tipo de serviço de calendário inválido.");
        return;
    }
    
    try {
        // Buscar a categoria pelos dados atuais
        auto categories = concreteService->getAllCategories();
        auto categoryIt = std::find_if(categories.begin(), categories.end(),
            [categoryId](const auto& category) { return category && category->getId() == categoryId; });
        
        if (categoryIt == categories.end()) {
            QMessageBox::warning(this, "Erro", "Categoria não encontrada.");
            return;
        }
        
        auto& category = *categoryIt;
        QString categoryName = QString::fromStdString(category->getName());
        
        // Verificar eventos que usam esta categoria
        auto allEvents = concreteService->getAllEvents();
        std::vector<std::unique_ptr<Event>*> eventsToUpdate;
        
        for (auto& event : allEvents) {
            if (!event) continue;
            
            if (event->getCategory() && event->getCategory()->getId() == categoryId) {
                eventsToUpdate.push_back(&event);
            }
        }
        
        // Confirmação de exclusão com detalhes
        QString confirmMessage = QString("🗑️ <b>Tem certeza que deseja excluir a categoria '%1'?</b><br><br>").arg(categoryName);
        
        if (!eventsToUpdate.empty()) {
            confirmMessage += QString("📅 <b>%1 evento(s) ficarão SEM CATEGORIA</b><br>").arg(eventsToUpdate.size());
        } else {
            confirmMessage += "✅ <b>Nenhum evento está usando esta categoria</b><br>";
        }
        
        confirmMessage += "<br><i>Esta ação não pode ser desfeita.</i>";
        
        QMessageBox::StandardButton reply = QMessageBox::question(this, 
            "Confirmar Exclusão", confirmMessage,
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No);
        
        if (reply == QMessageBox::Yes) {
            // 1. Remover categoria dos eventos que a usam
            for (auto& eventPtr : eventsToUpdate) {
                (*eventPtr)->setCategory(nullptr);
                concreteService->updateEvent(**eventPtr);
            }
            
            // 2. Excluir a categoria
            if (concreteService->deleteCategory(categoryId)) {
                QMessageBox::information(this, "✅ Sucesso", 
                    QString("Categoria '%1' foi excluída com sucesso!<br><br>"
                           "📊 <b>Resumo:</b><br>"
                           "• %2 evento(s) atualizados (categoria removida)")
                           .arg(categoryName)
                           .arg(eventsToUpdate.size()));
                refreshAll(); // Recarregar todas as listas
            } else {
                QMessageBox::critical(this, "❌ Erro", 
                    "Falha ao excluir a categoria. Tente novamente.");
            }
        }
        
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erro", 
            QString("❌ <b>Erro ao excluir categoria:</b><br><br>%1").arg(e.what()));
    }
}

void MainWindow::onSearchTextChanged(const QString& /*text*/)
{
    // Atualizar lista de eventos com o novo filtro
    refreshEventList();
}

void MainWindow::onSearchFilterChanged(int /*index*/)
{
    // Atualizar lista de eventos com o novo tipo de filtro
    refreshEventList();
}

QString MainWindow::generateUniqueColor()
{
    // Lista de cores vibrantes e distintas
    static QStringList availableColors = {
        "#FF6B6B", // Vermelho coral
        "#4ECDC4", // Turquesa
        "#45B7D1", // Azul oceano
        "#FFA07A", // Salmão claro
        "#98D8C8", // Verde menta
        "#F7DC6F", // Amarelo dourado
        "#BB8FCE", // Roxo lavanda
        "#85C1E9", // Azul céu
        "#F8C471", // Laranja pêssego
        "#82E0AA", // Verde lima
        "#F1948A", // Rosa salmão
        "#AED6F1", // Azul claro
        "#D7BDE2", // Roxo claro
        "#A9DFBF", // Verde claro
        "#F9E79F", // Amarelo claro
        "#FAD7A0", // Bege dourado
        "#D5A6BD", // Rosa antigo
        "#A3E4D7", // Verde água
        "#D6EAF8", // Azul glacial
        "#FADBD8"  // Rosa bebê
    };
    
    // Obter cores já utilizadas
    QStringList usedColors;
    try {
        auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
        if (concreteService) {
            auto categories = concreteService->getAllCategories();
            for (const auto& category : categories) {
                usedColors.append(QString::fromStdString(category->getColor()));
            }
        }
    } catch (const std::exception&) {
        // Ignora erros e usa cor aleatória
    }
    
    // Filtrar cores disponíveis (remover as já usadas)
    QStringList unusedColors;
    for (const QString& color : availableColors) {
        if (!usedColors.contains(color, Qt::CaseInsensitive)) {
            unusedColors.append(color);
        }
    }
    
    // Se ainda há cores disponíveis, usar uma aleatória
    if (!unusedColors.isEmpty()) {
        int randomIndex = QRandomGenerator::global()->bounded(unusedColors.size());
        return unusedColors[randomIndex];
    }
    
    // Se todas as cores estão em uso, gerar uma cor aleatória
    int r = QRandomGenerator::global()->bounded(100, 255); // Evita cores muito escuras
    int g = QRandomGenerator::global()->bounded(100, 255);
    int b = QRandomGenerator::global()->bounded(100, 255);
    
    return QString("#%1%2%3")
        .arg(r, 2, 16, QChar('0'))
        .arg(g, 2, 16, QChar('0'))
        .arg(b, 2, 16, QChar('0')).toUpper();
}
