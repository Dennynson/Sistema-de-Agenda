#ifndef AGENDA_GUI_MAIN_WINDOW_H
#define AGENDA_GUI_MAIN_WINDOW_H

// Qt6 dependency - handled gracefully by CMakeLists.txt
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QComboBox>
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
    QListWidget* usersList;
    QListWidget* categoriesList;
    QListWidget* eventsList;
    QLabel* statsLabel;
    QLineEdit* searchBox;
    QComboBox* searchFilter;

public:
    explicit MainWindow(std::shared_ptr<ICalendarService> calendarService,
                       QWidget* parent = nullptr);
    ~MainWindow() = default;

private:
    void initializeBackend();
    void setupUI();
    void setupMenuBar();
    void setupStatusBar();
    void refreshAll();
    void refreshEventList();
    void refreshUsersList();
    void refreshCategoriesList();
    void updateStatsLabel();
    QString generateUniqueColor();

private slots:
    void onNewEvent();
    void onAbout();
    void createEvent();
    void editEvent();
    void deleteEvent();
    void createUser();
    void editUser();
    void deleteUser();
    void createCategory();
    void editCategory();
    void deleteCategory();
    void onSearchTextChanged(const QString& text);
    void onSearchFilterChanged(int index);
};

#endif // MAIN_WINDOW_H