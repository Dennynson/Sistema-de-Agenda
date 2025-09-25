#ifndef AGENDA_GUI_MAIN_WINDOW_H
#define AGENDA_GUI_MAIN_WINDOW_H

// Qt6 dependency - handled gracefully by CMakeLists.txt
#include <QtWidgets/QMainWindow>
#include <memory>

// Forward declarations
class ICalendarService;
class CalendarWidget;

/**
 * @brief Janela principal da aplicação
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    std::shared_ptr<ICalendarService> calendarService;
    CalendarWidget* calendarWidget;

public:
    explicit MainWindow(std::shared_ptr<ICalendarService> calendarService,
                       QWidget* parent = nullptr);

private slots:
    void onNewEvent();
    void onAbout();
};

#endif // MAIN_WINDOW_H