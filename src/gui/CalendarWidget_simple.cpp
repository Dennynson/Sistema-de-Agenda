#include "gui/CalendarWidget.h"
#include "persistence/CalendarService.h"
#include "domain/Event.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QListWidget>
#include <QDate>
#include <QMessageBox>

CalendarWidget::CalendarWidget(std::shared_ptr<ICalendarService> calendarService, QWidget *parent)
    : QWidget(parent)
    , calendarService(calendarService)
    , currentViewMode(MonthView)
    , currentDate(QDate::currentDate())
{
    setupUI();
    refreshEvents();
}

void CalendarWidget::setupUI()
{
    auto mainLayout = new QVBoxLayout(this);
    
    // Header simples
    currentDateLabel = new QLabel(currentDate.toString("MMMM yyyy"));
    currentDateLabel->setAlignment(Qt::AlignCenter);
    currentDateLabel->setStyleSheet("font-size: 18px; font-weight: bold; padding: 10px;");
    mainLayout->addWidget(currentDateLabel);
    
    // Navegação simples
    auto navLayout = new QHBoxLayout();
    btnPrevious = new QPushButton("‹ Anterior");
    btnNext = new QPushButton("Próximo ›");
    
    connect(btnPrevious, &QPushButton::clicked, this, &CalendarWidget::navigatePrevious);
    connect(btnNext, &QPushButton::clicked, this, &CalendarWidget::navigateNext);
    
    navLayout->addWidget(btnPrevious);
    navLayout->addStretch();
    navLayout->addWidget(btnNext);
    mainLayout->addLayout(navLayout);
    
    // Vista do calendário (simplificada)
    auto calendarInfo = new QLabel("📅 Vista do Calendário\n\n"
                                   "🚧 Interface em desenvolvimento\n\n"
                                   "Por enquanto, use o CLI para:\n"
                                   "• Criar eventos\n"
                                   "• Editar eventos\n"
                                   "• Listar eventos\n\n"
                                   "Execute: ./build/agenda_cli.exe");
    calendarInfo->setAlignment(Qt::AlignCenter);
    calendarInfo->setStyleSheet("border: 2px dashed #ccc; padding: 40px; color: #666;");
    mainLayout->addWidget(calendarInfo);
    
    updateCurrentDateLabel();
}

void CalendarWidget::refreshEvents()
{
    // Implementação simplificada
    updateCurrentDateLabel();
}

void CalendarWidget::updateCurrentDateLabel()
{
    if (currentDateLabel) {
        currentDateLabel->setText(currentDate.toString("MMMM yyyy"));
    }
}

void CalendarWidget::navigatePrevious()
{
    currentDate = currentDate.addMonths(-1);
    updateCurrentDateLabel();
    emit dateChanged(currentDate);
}

void CalendarWidget::navigateNext()
{
    currentDate = currentDate.addMonths(1);
    updateCurrentDateLabel();
    emit dateChanged(currentDate);
}

void CalendarWidget::setViewMode(ViewMode mode)
{
    currentViewMode = mode;
    // TODO: Implementar mudança de vista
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

// Implementação simplificada do DayCell
DayCell::DayCell(QWidget* parent) : QWidget(parent), currentMonth(true)
{
    setMinimumSize(50, 50);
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
    Q_UNUSED(event);
    // Implementação simplificada
}

void DayCell::mousePressEvent(QMouseEvent* event)
{
    Q_UNUSED(event);
    emit clicked(cellDate);
}