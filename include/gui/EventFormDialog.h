#ifndef AGENDA_GUI_EVENT_FORM_DIALOG_H
#define AGENDA_GUI_EVENT_FORM_DIALOG_H

// Qt6 dependency - handled gracefully by CMakeLists.txt
#include <QtWidgets/QDialog>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QDateTimeEdit>
#include <memory>

// Forward declarations
class Event;

/**
 * @brief Diálogo para criação e edição de eventos
 */
class EventFormDialog : public QDialog {
    Q_OBJECT

private:
    QLineEdit* titleEdit;
    QDateTimeEdit* startDateTimeEdit;
    QDateTimeEdit* endDateTimeEdit;

public:
    explicit EventFormDialog(QWidget* parent = nullptr);

    std::unique_ptr<Event> getEvent() const;

private slots:
    void accept() override;
};

#endif // EVENT_FORM_DIALOG_H