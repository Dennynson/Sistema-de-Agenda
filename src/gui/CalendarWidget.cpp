#include "gui/CalendarWidget.h"
#include "persistence/CalendarService.h"  // Para métodos concretos
#include "domain/Event.h"  // Para acessar propriedades do evento
#include "domain/Category.h"  // Para acessar propriedades da categoria
#include "domain/Recurrence.h"  // Para verificar recorrência
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QDate>
#include <QMessageBox>
#include <QScrollArea>
#include <QDateTime>
#include <QDebug>  // Para logs de debug
#include <chrono>

CalendarWidget::CalendarWidget(std::shared_ptr<ICalendarService> calendarService, QWidget *parent)
    : QWidget(parent)
    , calendarService(calendarService)
    , currentViewMode(MonthView)
    , currentDate(QDate::currentDate())
{
    setupUI();
}

void CalendarWidget::setupUI()
{
    setMinimumSize(600, 400);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Header com navegação
    QHBoxLayout* headerLayout = new QHBoxLayout();
    
    QPushButton* prevButton = new QPushButton("< Anterior", this);
    connect(prevButton, &QPushButton::clicked, this, &CalendarWidget::navigatePrevious);
    
    currentDateLabel = new QLabel(this);
    currentDateLabel->setAlignment(Qt::AlignCenter);
    currentDateLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    
    QPushButton* nextButton = new QPushButton("Próximo >", this);
    connect(nextButton, &QPushButton::clicked, this, &CalendarWidget::navigateNext);
    
    headerLayout->addWidget(prevButton);
    headerLayout->addWidget(currentDateLabel, 1);
    headerLayout->addWidget(nextButton);
    
    mainLayout->addLayout(headerLayout);
    
    // Área do calendário com scroll
    scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    
    // Widget que vai conter o calendário
    calendarContentWidget = new QWidget();
    scrollArea->setWidget(calendarContentWidget);
    
    mainLayout->addWidget(scrollArea, 1);
    
    updateCurrentDateLabel();
    setupCalendarGrid();
}

void CalendarWidget::updateCurrentDateLabel()
{
    // Meses em português
    QStringList mesesPortugues = {
        "Janeiro", "Fevereiro", "Março", "Abril", "Maio", "Junho",
        "Julho", "Agosto", "Setembro", "Outubro", "Novembro", "Dezembro"
    };
    
    QString mesNome = mesesPortugues[currentDate.month() - 1];  // month() retorna 1-12
    QString dateText = QString("%1 %2").arg(mesNome).arg(currentDate.year());
    currentDateLabel->setText(dateText);
}

void CalendarWidget::setupCalendarGrid()
{
    qDebug() << "=== SETUP CALENDAR GRID INICIADO ===";
    qDebug() << "Data atual:" << currentDate.toString("dd/MM/yyyy");
    
    // Layout principal do widget
    QVBoxLayout* mainLayout = new QVBoxLayout(calendarContentWidget);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(5);
    
    // === CABEÇALHO DOS DIAS DA SEMANA ===
    QWidget* headerWidget = new QWidget();
    QHBoxLayout* headerLayout = new QHBoxLayout(headerWidget);
    headerLayout->setContentsMargins(0, 0, 0, 0);
    headerLayout->setSpacing(1);
    
    QStringList weekDays = {"Domingo", "Segunda", "Terça", "Quarta", "Quinta", "Sexta", "Sábado"};
    
    for (const QString& day : weekDays) {
        QLabel* dayLabel = new QLabel(day);
        dayLabel->setAlignment(Qt::AlignCenter);
        dayLabel->setStyleSheet(
            "background-color: #343a40; color: white; font-weight: bold; "
            "padding: 10px; border: 1px solid #495057; font-size: 11px;"
        );
        dayLabel->setFixedHeight(35);
        headerLayout->addWidget(dayLabel);
    }
    mainLayout->addWidget(headerWidget);
    
    // === DADOS DO MÊS ATUAL ===
    QDate firstDay(currentDate.year(), currentDate.month(), 1);
    int daysInMonth = firstDay.daysInMonth();  // Método Qt para obter dias no mês
    int startWeekDay = firstDay.dayOfWeek();   // 1=Segunda, 7=Domingo
    
    // Converter para nosso sistema (0=Domingo, 6=Sábado)
    int startColumn = (startWeekDay == 7) ? 0 : startWeekDay;
    
    qDebug() << "Primeiro dia do mês:" << firstDay.toString("dd/MM/yyyy");
    qDebug() << "Dias no mês:" << daysInMonth;
    qDebug() << "Dia da semana do primeiro dia:" << startWeekDay << "-> coluna" << startColumn;
    
    // === GRID DOS DIAS ===
    QWidget* gridWidget = new QWidget();
    QGridLayout* gridLayout = new QGridLayout(gridWidget);
    gridLayout->setContentsMargins(0, 0, 0, 0);
    gridLayout->setSpacing(1);
    
    // Buscar eventos do mês
    auto eventsInMonth = getEventsForMonth(currentDate);
    qDebug() << "Eventos encontrados no mês:" << eventsInMonth.size();
    
    // === PREENCHER GRID: 6 semanas x 7 dias = 42 células ===
    int cellCount = 0;
    
    for (int week = 0; week < 6; week++) {  // Máximo 6 semanas
        for (int day = 0; day < 7; day++) {  // 7 dias por semana
            
            // Calcular qual dia do mês esta célula representa
            int dayOfMonth = cellCount - startColumn + 1;
            
            QWidget* cellWidget = new QWidget();
            cellWidget->setFixedSize(100, 80);
            
            if (dayOfMonth >= 1 && dayOfMonth <= daysInMonth) {
                // === CÉLULA COM DIA VÁLIDO ===
                QDate cellDate(currentDate.year(), currentDate.month(), dayOfMonth);
                
                QVBoxLayout* cellLayout = new QVBoxLayout(cellWidget);
                cellLayout->setContentsMargins(2, 2, 2, 2);
                cellLayout->setSpacing(1);
                
                // Número do dia
                QLabel* dayNumber = new QLabel(QString::number(dayOfMonth));
                dayNumber->setAlignment(Qt::AlignTop | Qt::AlignLeft);
                dayNumber->setStyleSheet("font-weight: bold; font-size: 12px; color: #333;");
                cellLayout->addWidget(dayNumber);
                
                // Eventos do dia
                int eventCount = 0;
                for (const auto& event : eventsInMonth) {
                    if (event.date == cellDate && eventCount < 2) {  // Máximo 2 eventos por célula
                        QString title = event.title.length() > 8 ? event.title.left(6) + ".." : event.title;
                        QLabel* eventLabel = new QLabel(title);
                        eventLabel->setStyleSheet(QString(
                            "background-color: %1; color: black; padding: 1px 2px; "
                            "border-radius: 2px; font-size: 8px; font-weight: bold;"
                        ).arg(event.categoryColor.isEmpty() ? "#007bff" : event.categoryColor));
                        eventLabel->setFixedHeight(12);
                        eventLabel->setToolTip(event.title + "\n" + event.description);
                        cellLayout->addWidget(eventLabel);
                        eventCount++;
                    }
                }
                
                cellLayout->addStretch();
                
                // Destaque para hoje
                if (cellDate == QDate::currentDate()) {
                    cellWidget->setStyleSheet("background-color: #e7f3ff; border: 2px solid #007bff;");
                } else {
                    cellWidget->setStyleSheet("background-color: white; border: 1px solid #dee2e6;");
                }
                
            } else {
                // === CÉLULA VAZIA ===
                cellWidget->setStyleSheet("background-color: #f8f9fa; border: 1px solid #dee2e6;");
            }
            
            gridLayout->addWidget(cellWidget, week, day);
            cellCount++;
            
            // Se já preenchemos todos os dias do mês e estamos no final de uma semana, parar
            if (dayOfMonth > daysInMonth && day == 6) {
                goto grid_complete;
            }
        }
    }
    
    grid_complete:
    mainLayout->addWidget(gridWidget);
    mainLayout->addStretch();
    
    qDebug() << "=== SETUP CALENDAR GRID FINALIZADO ===";
}

std::vector<CalendarWidget::EventInfo> CalendarWidget::getEventsForMonth(const QDate& month)
{
    std::vector<EventInfo> eventInfos;
    
    try {
        // Cast para CalendarService concreto
        auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
        if (!concreteService) {
            qDebug() << "CalendarWidget: Serviço concreto não disponível";
            return eventInfos;
        }
        
        auto events = concreteService->getAllEvents();
        qDebug() << "CalendarWidget: Carregados" << events.size() << "eventos para o mês" << month.toString();
        
        // Definir intervalo do mês
        QDate firstDayOfMonth(month.year(), month.month(), 1);
        QDate lastDayOfMonth(month.year(), month.month(), month.daysInMonth());
        
        for (const auto& event : events) {
            if (!event) continue;
            
            // Converter std::chrono para QDate
            auto startTime = std::chrono::system_clock::to_time_t(event->getStartDateTime());
            QDate eventDate = QDateTime::fromSecsSinceEpoch(startTime).date();
            
            // Se evento está no passado muito distante ou futuro muito distante, ignora
            if (eventDate < firstDayOfMonth.addYears(-1) || eventDate > lastDayOfMonth.addYears(1)) {
                continue;
            }
            
            auto recurrence = event->getRecurrence();
            
            if (!recurrence) {
                // === EVENTO ÚNICO (sem recorrência) ===
                if (eventDate >= firstDayOfMonth && eventDate <= lastDayOfMonth) {
                    EventInfo info;
                    info.id = event->getId();
                    info.title = QString::fromStdString(event->getTitle());
                    info.description = QString::fromStdString(event->getDescription());
                    info.date = eventDate;
                    
                    // Informações da categoria (se existir)
                    auto category = event->getCategory();
                    if (category) {
                        info.category = QString::fromStdString(category->getName());
                        info.categoryColor = QString::fromStdString(category->getColor());
                    } else {
                        info.categoryColor = "#6c757d"; // Cor padrão
                    }
                    
                    eventInfos.push_back(info);
                    qDebug() << "CalendarWidget: Evento único adicionado:" << info.title << "em" << eventDate.toString();
                }
            } else {
                // === EVENTO RECORRENTE ===
                // Gerar ocorrências do evento recorrente no mês atual
                auto monthEndTime = std::chrono::system_clock::from_time_t(
                    QDateTime(lastDayOfMonth, QTime(23, 59, 59)).toSecsSinceEpoch()
                );
                
                qDebug() << "CalendarWidget: Processando evento recorrente" << QString::fromStdString(event->getTitle());
                
                // SEMPRE começar da data original do evento
                auto currentOccurrence = event->getStartDateTime();
                
                // Se o evento original é muito anterior, avançar até próximo ao mês atual
                auto firstDayOfMonthTime = std::chrono::system_clock::from_time_t(
                    QDateTime(firstDayOfMonth, QTime(0, 0)).toSecsSinceEpoch()
                );
                
                // Avançar as ocorrências até que estejam próximas do mês atual
                while (currentOccurrence < firstDayOfMonthTime) {
                    auto nextOccurrence = recurrence->getNextOccurrence(currentOccurrence);
                    if (nextOccurrence <= currentOccurrence) {
                        // Evitar loops infinitos se getNextOccurrence não avança
                        break;
                    }
                    currentOccurrence = nextOccurrence;
                }
                
                // Agora gerar ocorrências no mês atual (máximo 50 para evitar loops infinitos)
                int maxOccurrences = 50;
                int occurrenceCount = 0;
                
                while (currentOccurrence <= monthEndTime && occurrenceCount < maxOccurrences) {
                    auto occurrenceTime = std::chrono::system_clock::to_time_t(currentOccurrence);
                    QDate occurrenceDate = QDateTime::fromSecsSinceEpoch(occurrenceTime).date();
                    
                    // Se a ocorrência está dentro do mês, adiciona ao calendário
                    if (occurrenceDate >= firstDayOfMonth && occurrenceDate <= lastDayOfMonth) {
                        EventInfo info;
                        info.id = event->getId();
                        info.title = QString::fromStdString(event->getTitle());
                        info.description = QString::fromStdString(event->getDescription());
                        info.date = occurrenceDate;
                        
                        // Informações da categoria (se existir)
                        auto category = event->getCategory();
                        if (category) {
                            info.category = QString::fromStdString(category->getName());
                            info.categoryColor = QString::fromStdString(category->getColor());
                        } else {
                            info.categoryColor = "#6c757d"; // Cor padrão cinza para eventos sem categoria
                        }
                        
                        eventInfos.push_back(info);
                        qDebug() << "CalendarWidget: Ocorrência recorrente adicionada:" << info.title << "em" << occurrenceDate.toString();
                    }
                    
                    // Calcular próxima ocorrência
                    auto nextOccurrence = recurrence->getNextOccurrence(currentOccurrence);
                    if (nextOccurrence <= currentOccurrence) {
                        // Evitar loops infinitos se getNextOccurrence não avança
                        break;
                    }
                    currentOccurrence = nextOccurrence;
                    occurrenceCount++;
                }
                
                qDebug() << "CalendarWidget: Evento recorrente" << QString::fromStdString(event->getTitle()) 
                         << "gerou" << occurrenceCount << "ocorrências no período";
            }
        }
    } catch (const std::exception& e) {
        qDebug() << "CalendarWidget: Erro ao carregar eventos:" << e.what();
    }
    
    qDebug() << "CalendarWidget: Total de eventos no mês:" << eventInfos.size();
    return eventInfos;
}

void CalendarWidget::refreshEvents()
{
    qDebug() << "=== REFRESH EVENTS INICIADO ===";
    qDebug() << "Mês atual:" << currentDate.toString("MM/yyyy");
    
    // DESTRUIÇÃO COMPLETA do widget anterior
    if (calendarContentWidget) {
        // Remover da interface
        calendarContentWidget->setParent(nullptr);
        calendarContentWidget->deleteLater();
        calendarContentWidget = nullptr;
        qDebug() << "Widget anterior DESTRUÍDO";
    }
    
    // CRIAR NOVO WIDGET do zero
    calendarContentWidget = new QWidget();
    
    // Recriar o calendário completamente novo
    setupCalendarGrid();
    
    // Adicionar ao scroll area usando referência direta
    if (scrollArea) {
        scrollArea->setWidget(calendarContentWidget);
        qDebug() << "Novo widget adicionado ao scroll";
    } else {
        qDebug() << "ERRO: ScrollArea não encontrado!";
    }
    
    qDebug() << "=== REFRESH EVENTS FINALIZADO ===";
}

void CalendarWidget::navigatePrevious()
{
    if (currentViewMode == MonthView) {
        // Navegação segura de mês
        if (currentDate.month() == 1) {
            currentDate = QDate(currentDate.year() - 1, 12, 1);
        } else {
            currentDate = QDate(currentDate.year(), currentDate.month() - 1, 1);
        }
    }
    updateCurrentDateLabel();
    refreshEvents();
}

void CalendarWidget::navigateNext()
{
    if (currentViewMode == MonthView) {
        // Navegação segura de mês
        if (currentDate.month() == 12) {
            currentDate = QDate(currentDate.year() + 1, 1, 1);
        } else {
            currentDate = QDate(currentDate.year(), currentDate.month() + 1, 1);
        }
    }
    updateCurrentDateLabel();
    refreshEvents();
}

void CalendarWidget::setViewMode(ViewMode mode)
{
    currentViewMode = mode;
    updateCurrentDateLabel();
    refreshEvents();
}

void CalendarWidget::setCurrentDate(const QDate& date)
{
    currentDate = date;
    updateCurrentDateLabel();
    refreshEvents();
}

void CalendarWidget::refresh()
{
    refreshEvents();
}