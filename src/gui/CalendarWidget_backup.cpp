#include "gui/CalendarWidget.h"

// Qt includes
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QCalendarWidget>
#include <QListWidget>
#include <QListWidgetItem>
#include <QStackedWidget>
#include <QScrollArea>
#include <QFrame>
#include <QDate>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QPainter>
#include <QStyleOption>
#include <QColor>
#include <QFont>

// Backend includes
#include "persistence/CalendarService.h"
#include "domain/Event.h"

// STL includes
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <sstream>

CalendarWidget::CalendarWidget(std::shared_ptr<ICalendarService> calendarService, QWidget *parent)
    : QWidget(parent)
    , calendarService(calendarService)
    , currentViewMode(MonthView)
    , currentDate(QDate::currentDate())
{
    setupUI();
    connectSignals();
    refreshEvents();
}

// Remove o destructor explícito
// CalendarWidget::~CalendarWidget() = default;

// Remove o método setCalendarService que não é mais necessário
// void CalendarWidget::setCalendarService(CalendarService* service)

void CalendarWidget::setViewMode(ViewMode mode)
{
    currentViewMode = mode;
    updateView();
}

void CalendarWidget::setCurrentDate(const QDate& date)
{
    currentDate = date;
    updateView();
}

void CalendarWidget::refreshEvents()
{
    if (!calendarService) return;
    
    try {
        events = calendarService->getAllEvents();
        updateView();
    } catch (const std::exception& e) {
        // Silencioso - a MainWindow já trata erros
        events.clear();
    }
}

void CalendarWidget::setupUI()
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    
    // === HEADER: NAVEGAÇÃO ===
    createNavigationHeader(mainLayout);
    
    // === ÁREA PRINCIPAL: CALENDÁRIO ===
    stackedWidget = new QStackedWidget();
    mainLayout->addWidget(stackedWidget);
    
    // Criar as 3 visualizações
    createMonthView();
    createWeekView();
    createDayView();
    
    // Inicializar com visualização mensal
    stackedWidget->setCurrentIndex(0);
}

void CalendarWidget::createNavigationHeader(QVBoxLayout* mainLayout)
{
    auto headerFrame = new QFrame();
    headerFrame->setFrameStyle(QFrame::StyledPanel);
    headerFrame->setMaximumHeight(60);
    
    auto headerLayout = new QHBoxLayout(headerFrame);
    
    // Botões de navegação
    btnPrevious = new QPushButton("◀ Anterior");
    btnNext = new QPushButton("Próximo ▶");
    
    // Label com data atual
    currentDateLabel = new QLabel();
    currentDateLabel->setAlignment(Qt::AlignCenter);
    currentDateLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    
    // Botões de modo de visualização
    btnMonthView = new QPushButton("📅 Mês");
    btnWeekView = new QPushButton("📊 Semana");
    btnDayView = new QPushButton("📋 Dia");
    
    btnMonthView->setCheckable(true);
    btnWeekView->setCheckable(true);
    btnDayView->setCheckable(true);
    btnMonthView->setChecked(true);
    
    // Layout do header
    headerLayout->addWidget(btnPrevious);
    headerLayout->addStretch();
    headerLayout->addWidget(btnMonthView);
    headerLayout->addWidget(btnWeekView);
    headerLayout->addWidget(btnDayView);
    headerLayout->addStretch();
    headerLayout->addWidget(currentDateLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(btnNext);
    
    mainLayout->addWidget(headerFrame);
}

void CalendarWidget::createMonthView()
{
    auto monthWidget = new QWidget();
    auto layout = new QVBoxLayout(monthWidget);
    
    // Grid do calendário mensal
    monthGrid = new QGridLayout();
    monthGrid->setSpacing(1);
    
    // Headers dos dias da semana
    QStringList dayNames = {"Dom", "Seg", "Ter", "Qua", "Qui", "Sex", "Sáb"};
    for (int i = 0; i < 7; ++i) {
        auto dayLabel = new QLabel(dayNames[i]);
        dayLabel->setAlignment(Qt::AlignCenter);
        dayLabel->setStyleSheet("font-weight: bold; background-color: #e0e0e0; padding: 5px;");
        monthGrid->addWidget(dayLabel, 0, i);
    }
    
    // Células do calendário (6 semanas × 7 dias = 42 células)
    for (int week = 1; week <= 6; ++week) {
        for (int day = 0; day < 7; ++day) {
            auto dayCell = new DayCell();
            dayCell->setMinimumSize(100, 80);
            connect(dayCell, &DayCell::clicked, this, &CalendarWidget::onDayCellClicked);
            connect(dayCell, &DayCell::eventClicked, this, &CalendarWidget::eventClicked);
            
            monthCells.append(dayCell);
            monthGrid->addWidget(dayCell, week, day);
        }
    }
    
    layout->addLayout(monthGrid);
    stackedWidget->addWidget(monthWidget);
}

void CalendarWidget::createWeekView()
{
    auto weekWidget = new QWidget();
    auto layout = new QVBoxLayout(weekWidget);
    
    // Headers dos dias da semana
    auto headerLayout = new QHBoxLayout();
    QStringList dayNames = {"Domingo", "Segunda", "Terça", "Quarta", "Quinta", "Sexta", "Sábado"};
    
    for (const QString& dayName : dayNames) {
        auto dayLabel = new QLabel(dayName);
        dayLabel->setAlignment(Qt::AlignCenter);
        dayLabel->setStyleSheet("font-weight: bold; background-color: #f0f0f0; padding: 10px;");
        headerLayout->addWidget(dayLabel);
    }
    layout->addLayout(headerLayout);
    
    // Grid da semana
    weekGrid = new QGridLayout();
    weekGrid->setSpacing(2);
    
    // Criar células para os 7 dias da semana
    for (int day = 0; day < 7; ++day) {
        auto dayCell = new DayCell();
        dayCell->setMinimumSize(120, 400);
        connect(dayCell, &DayCell::clicked, this, &CalendarWidget::onDayCellClicked);
        connect(dayCell, &DayCell::eventClicked, this, &CalendarWidget::eventClicked);
        
        weekCells.append(dayCell);
        weekGrid->addWidget(dayCell, 0, day);
    }
    
    layout->addLayout(weekGrid);
    stackedWidget->addWidget(weekWidget);
}

void CalendarWidget::createDayView()
{
    auto dayWidget = new QWidget();
    auto layout = new QVBoxLayout(dayWidget);
    
    // Header do dia
    dayHeaderLabel = new QLabel();
    dayHeaderLabel->setAlignment(Qt::AlignCenter);
    dayHeaderLabel->setStyleSheet("font-size: 18px; font-weight: bold; padding: 15px; background-color: #f5f5f5;");
    layout->addWidget(dayHeaderLabel);
    
    // Lista de eventos do dia
    dayEventsList = new QListWidget();
    dayEventsList->setAlternatingRowColors(true);
    layout->addWidget(dayEventsList);
    
    stackedWidget->addWidget(dayWidget);
}

void CalendarWidget::connectSignals()
{
    // Navegação
    connect(btnPrevious, &QPushButton::clicked, this, &CalendarWidget::navigatePrevious);
    connect(btnNext, &QPushButton::clicked, this, &CalendarWidget::navigateNext);
    
    // Mudança de visualização
    connect(btnMonthView, &QPushButton::clicked, [this]() { 
        setViewMode(MonthView);
        updateViewButtons();
    });
    connect(btnWeekView, &QPushButton::clicked, [this]() { 
        setViewMode(WeekView);
        updateViewButtons();
    });
    connect(btnDayView, &QPushButton::clicked, [this]() { 
        setViewMode(DayView);
        updateViewButtons();
    });
    
    // Eventos do dia
    connect(dayEventsList, &QListWidget::itemDoubleClicked, [this](QListWidgetItem* item) {
        int eventId = item->data(Qt::UserRole).toInt();
        emit eventClicked(eventId);
    });
}

void CalendarWidget::updateView()
{
    updateCurrentDateLabel();
    
    switch (currentViewMode) {
        case MonthView:
            updateMonthView();
            stackedWidget->setCurrentIndex(0);
            break;
        case WeekView:
            updateWeekView();
            stackedWidget->setCurrentIndex(1);
            break;
        case DayView:
            updateDayView();
            stackedWidget->setCurrentIndex(2);
            break;
    }
}

void CalendarWidget::updateCurrentDateLabel()
{
    QString dateText;
    
    switch (currentViewMode) {
        case MonthView:
            dateText = currentDate.toString("MMMM yyyy");
            break;
        case WeekView: {
            QDate startOfWeek = currentDate.addDays(-(currentDate.dayOfWeek() % 7));
            QDate endOfWeek = startOfWeek.addDays(6);
            dateText = QString("%1 - %2").arg(startOfWeek.toString("dd/MM")).arg(endOfWeek.toString("dd/MM/yyyy"));
            break;
        }
        case DayView:
            dateText = currentDate.toString("dddd, dd 'de' MMMM 'de' yyyy");
            break;
    }
    
    currentDateLabel->setText(dateText);
}

void CalendarWidget::updateViewButtons()
{
    btnMonthView->setChecked(currentViewMode == MonthView);
    btnWeekView->setChecked(currentViewMode == WeekView);
    btnDayView->setChecked(currentViewMode == DayView);
}

void CalendarWidget::updateMonthView()
{
    QDate firstDayOfMonth(currentDate.year(), currentDate.month(), 1);
    QDate startDate = firstDayOfMonth.addDays(-(firstDayOfMonth.dayOfWeek() % 7));
    
    for (int i = 0; i < monthCells.size(); ++i) {
        QDate cellDate = startDate.addDays(i);
        monthCells[i]->setDate(cellDate);
        monthCells[i]->setCurrentMonth(cellDate.month() == currentDate.month());
        
        // Adicionar eventos do dia
        auto dayEvents = getEventsForDate(cellDate);
        monthCells[i]->setEvents(dayEvents);
    }
}

void CalendarWidget::updateWeekView()
{
    QDate startOfWeek = currentDate.addDays(-(currentDate.dayOfWeek() % 7));
    
    for (int i = 0; i < weekCells.size(); ++i) {
        QDate cellDate = startOfWeek.addDays(i);
        weekCells[i]->setDate(cellDate);
        weekCells[i]->setCurrentMonth(true); // Sempre destaque na visualização semanal
        
        // Adicionar eventos do dia
        auto dayEvents = getEventsForDate(cellDate);
        weekCells[i]->setEvents(dayEvents);
    }
}

void CalendarWidget::updateDayView()
{
    dayHeaderLabel->setText(currentDate.toString("dddd, dd 'de' MMMM 'de' yyyy"));
    
    dayEventsList->clear();
    auto dayEvents = getEventsForDate(currentDate);
    
    for (const auto& eventInfo : dayEvents) {
        auto item = new QListWidgetItem();
        
        QString eventText = QString("🕐 %1 - %2\n📋 %3")
            .arg(eventInfo.timeText)
            .arg(eventInfo.title)
            .arg(eventInfo.description);
        
        if (!eventInfo.category.isEmpty()) {
            eventText += QString("\n🏷️ %1").arg(eventInfo.category);
        }
        
        item->setText(eventText);
        item->setData(Qt::UserRole, eventInfo.id);
        
        // Colorir por categoria se disponível
        if (!eventInfo.categoryColor.isEmpty()) {
            QColor color(eventInfo.categoryColor);
            color.setAlpha(50);
            item->setBackground(color);
        }
        
        dayEventsList->addItem(item);
    }
    
    if (dayEvents.isEmpty()) {
        auto item = new QListWidgetItem("📅 Nenhum evento agendado para este dia");
        item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
        dayEventsList->addItem(item);
    }
}

QList<CalendarWidget::EventInfo> CalendarWidget::getEventsForDate(const QDate& date)
{
    QList<EventInfo> dayEvents;
    
    if (!calendarService) return dayEvents;
    
    for (const auto& event : events) {
        auto eventDateTime = event->getStartDateTime();
        auto eventTime = std::chrono::system_clock::to_time_t(eventDateTime);
        auto eventTm = *std::localtime(&eventTime);
        
        QDate eventDate(eventTm.tm_year + 1900, eventTm.tm_mon + 1, eventTm.tm_mday);
        
        if (eventDate == date) {
            EventInfo info;
            info.id = event->getId();
            info.title = QString::fromStdString(event->getTitle());
            info.description = QString::fromStdString(event->getDescription());
            
            // Formatar horário
            char timeBuffer[10];
            std::strftime(timeBuffer, sizeof(timeBuffer), "%H:%M", &eventTm);
            info.timeText = QString(timeBuffer);
            
            // Categoria
            if (event->getCategory()) {
                info.category = QString::fromStdString(event->getCategory()->getName());
                info.categoryColor = QString::fromStdString(event->getCategory()->getColor());
            }
            
            dayEvents.append(info);
        }
    }
    
    // Ordenar por horário
    std::sort(dayEvents.begin(), dayEvents.end(), [](const EventInfo& a, const EventInfo& b) {
        return a.timeText < b.timeText;
    });
    
    return dayEvents;
}

void CalendarWidget::navigatePrevious()
{
    switch (currentViewMode) {
        case MonthView:
            currentDate = currentDate.addMonths(-1);
            break;
        case WeekView:
            currentDate = currentDate.addDays(-7);
            break;
        case DayView:
            currentDate = currentDate.addDays(-1);
            break;
    }
    updateView();
}

void CalendarWidget::navigateNext()
{
    switch (currentViewMode) {
        case MonthView:
            currentDate = currentDate.addMonths(1);
            break;
        case WeekView:
            currentDate = currentDate.addDays(7);
            break;
        case DayView:
            currentDate = currentDate.addDays(1);
            break;
    }
    updateView();
}

void CalendarWidget::onDayCellClicked(const QDate& date)
{
    currentDate = date;
    if (currentViewMode != DayView) {
        updateCurrentDateLabel();
    }
    emit dateClicked(date);
}

// === IMPLEMENTAÇÃO DA CLASSE DayCell ===

DayCell::DayCell(QWidget *parent)
    : QWidget(parent)
    , currentMonth(true)
{
    setMinimumSize(80, 60);
    setCursor(Qt::PointingHandCursor);
}

void DayCell::setDate(const QDate& date)
{
    cellDate = date;
    update();
}

void DayCell::setCurrentMonth(bool current)
{
    currentMonth = current;
    update();
}

void DayCell::setEvents(const QList<CalendarWidget::EventInfo>& eventList)
{
    events = eventList;
    update();
}

void DayCell::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event)
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    QRect rect = this->rect().adjusted(1, 1, -1, -1);
    
    // Cor de fundo
    QColor bgColor = Qt::white;
    if (!currentMonth) {
        bgColor = QColor(240, 240, 240);
    } else if (cellDate == QDate::currentDate()) {
        bgColor = QColor(220, 240, 255);
    }
    
    painter.fillRect(rect, bgColor);
    
    // Borda
    painter.setPen(QPen(QColor(200, 200, 200), 1));
    painter.drawRect(rect);
    
    // Número do dia
    painter.setPen(currentMonth ? Qt::black : Qt::gray);
    QFont font = painter.font();
    font.setBold(cellDate == QDate::currentDate());
    painter.setFont(font);
    
    QRect dayRect(rect.x(), rect.y(), rect.width(), 20);
    painter.drawText(dayRect, Qt::AlignCenter, QString::number(cellDate.day()));
    
    // Eventos (pequenos retângulos coloridos)
    int eventY = rect.y() + 25;
    int eventHeight = 3;
    int maxEvents = std::min(events.size(), (rect.height() - 30) / (eventHeight + 2));
    
    for (int i = 0; i < maxEvents; ++i) {
        QColor eventColor = QColor("#4CAF50"); // Verde padrão
        
        if (!events[i].categoryColor.isEmpty()) {
            eventColor = QColor(events[i].categoryColor);
        }
        
        QRect eventRect(rect.x() + 2, eventY, rect.width() - 4, eventHeight);
        painter.fillRect(eventRect, eventColor);
        
        eventY += eventHeight + 2;
    }
    
    // Indicador de mais eventos
    if (events.size() > maxEvents) {
        painter.setPen(Qt::gray);
        QFont smallFont = painter.font();
        smallFont.setPointSize(8);
        painter.setFont(smallFont);
        painter.drawText(rect.adjusted(2, 0, -2, -2), Qt::AlignBottom | Qt::AlignRight, 
                        QString("+%1").arg(events.size() - maxEvents));
    }
}

void DayCell::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        // Verificar se clicou em um evento
        int eventY = 25;
        int eventHeight = 3;
        int maxEvents = std::min(events.size(), (height() - 30) / (eventHeight + 2));
        
        for (int i = 0; i < maxEvents; ++i) {
            QRect eventRect(2, eventY, width() - 4, eventHeight);
            if (eventRect.contains(event->pos())) {
                emit eventClicked(events[i].id);
                return;
            }
            eventY += eventHeight + 2;
        }
        
        // Clique na célula (não em evento)
        emit clicked(cellDate);
    }
}