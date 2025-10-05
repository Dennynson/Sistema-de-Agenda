#ifndef AGENDA_GUI_EVENT_FORM_DIALOG_H
#define AGENDA_GUI_EVENT_FORM_DIALOG_H

// Qt6 dependency - handled gracefully by CMakeLists.txt
#include <QtWidgets/QDialog>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QDateTimeEdit>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QComboBox>
#include <memory>

// Forward declarations
class ICalendarService;

/**
 * @brief Diálogo para criação e edição de eventos
 */
class EventFormDialog : public QDialog {
    Q_OBJECT

private:
    QLineEdit* titleEdit;
    QTextEdit* descriptionEdit;
    QDateTimeEdit* startDateTimeEdit;
    QDateTimeEdit* endDateTimeEdit;
    QComboBox* categoryComboBox;     // Para selecionar categoria
    QComboBox* recurrenceComboBox;   // Para selecionar tipo de recorrência
    QComboBox* userComboBox;        // Para selecionar usuários
    QListWidget* participantsList;   // Lista de participantes selecionados
    std::shared_ptr<ICalendarService> calendarService;

public:
    explicit EventFormDialog(std::shared_ptr<ICalendarService> service, QWidget* parent = nullptr);
    
    // Getters para acessar os dados inseridos
    QString getTitle() const;
    QString getDescription() const;
    QDateTime getStartDateTime() const;
    QDateTime getEndDateTime() const;
    int getSelectedCategoryId() const;                   // ID da categoria selecionada
    int getSelectedRecurrenceType() const;               // Tipo de recorrência (0=nenhuma, 1=diária, 2=semanal, 3=mensal)
    std::vector<int> getSelectedParticipantIds() const;  // IDs dos participantes
    
    // Setters para pré-preencher na edição
    void setTitle(const QString& title);
    void setDescription(const QString& description);
    void setStartDateTime(const QDateTime& dateTime);
    void setEndDateTime(const QDateTime& dateTime);
    void setCategoryId(int categoryId);                          // Para pré-selecionar categoria
    void setRecurrenceType(int type);                            // Para pré-selecionar recorrência
    void setParticipants(const std::vector<int>& participantIds);  // Para pré-selecionar participantes

private slots:
    void accept() override;
    void addParticipant();      // Adicionar participante selecionado
    void removeParticipant();   // Remover participante da lista
};

#endif // AGENDA_GUI_EVENT_FORM_DIALOG_H