#ifndef AGENDA_GUI_CALENDAR_WIDGET_H
#define AGENDA_GUI_CALENDAR_WIDGET_H

// Qt6 dependency - handled gracefully by CMakeLists.txt
#include <QtWidgets/QWidget>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QListWidget>
#include <QtCore/QDate>
#include <QtCore/QList>
#include <memory>
#include <vector>

// Forward declarations
class ICalendarService;
class Event;

/**
 * @brief Widget principal do calendário
 */
class CalendarWidget : public QWidget {
    Q_OBJECT

public:
    enum ViewMode {
        MonthView,
        WeekView,
        DayView
    };

    struct EventInfo {
        int id;
        QString title;
        QString description;
        QDate date;
        QString color;
        QString timeText;
        QString category;
        QString categoryColor;
    };

private:
    std::shared_ptr<ICalendarService> calendarService;
    ViewMode currentViewMode;
    QDate currentDate;
    
    // UI Components básicos
    QLabel* currentDateLabel;
    QPushButton* btnPrevious;
    QPushButton* btnNext;
    QWidget* calendarContentWidget;  // Widget que contém o grid do calendário
    class QScrollArea* scrollArea;   // Referência direta ao scroll area

public:
    explicit CalendarWidget(std::shared_ptr<ICalendarService> calendarService,
                           QWidget* parent = nullptr);
    
    // Public methods
    void setViewMode(ViewMode mode);
    void setCurrentDate(const QDate& date);
    void refreshEvents();

private:
    // UI Setup
    void setupUI();
    void setupCalendarGrid();       // Configura o grid visual do calendário
    void updateCurrentDateLabel();
    std::vector<EventInfo> getEventsForMonth(const QDate& month);  // Busca eventos do mês

private slots:
    void navigatePrevious();
    void navigateNext();

public slots:
    void refresh();

signals:
    void eventSelected(int eventId);
    void dateChanged(const QDate& date);
};

#endif // AGENDA_GUI_CALENDAR_WIDGET_H