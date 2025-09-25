#ifndef AGENDA_GUI_CALENDAR_WIDGET_H
#define AGENDA_GUI_CALENDAR_WIDGET_H

// Qt6 dependency - handled gracefully by CMakeLists.txt
#include <QtWidgets/QWidget>
#include <memory>

// Forward declarations
class ICalendarService;

/**
 * @brief Widget principal do calendário
 */
class CalendarWidget : public QWidget {
    Q_OBJECT

private:
    std::shared_ptr<ICalendarService> calendarService;

public:
    explicit CalendarWidget(std::shared_ptr<ICalendarService> calendarService,
                           QWidget* parent = nullptr);

public slots:
    void refresh();

signals:
    void eventSelected(int eventId);
};

#endif // AGENDA_GUI_CALENDAR_WIDGET_H