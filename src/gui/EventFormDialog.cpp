#include "gui/EventFormDialog.h"
#include "interfaces/ICalendarService.h"
#include "persistence/CalendarService.h"  // Para métodos específicos
#include "domain/User.h"  // Para acessar métodos da classe User
#include "domain/Category.h"  // Para acessar métodos da classe Category
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QComboBox>

EventFormDialog::EventFormDialog(std::shared_ptr<ICalendarService> service, QWidget *parent)
    : QDialog(parent), calendarService(service)
{
    setWindowTitle("📅 Novo Evento");
    setModal(true);
    resize(500, 400);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // Título do diálogo
    QLabel* headerLabel = new QLabel("<h2 style='color: #495057;'>✨ Criar Novo Evento</h2>");
    headerLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(headerLabel);
    
    // Form layout
    QFormLayout* formLayout = new QFormLayout();
    formLayout->setVerticalSpacing(12);
    
    // Campo título
    titleEdit = new QLineEdit(this);
    titleEdit->setPlaceholderText("Ex: Reunião de equipe, Aniversário...");
    titleEdit->setMinimumHeight(35);
    titleEdit->setStyleSheet("QLineEdit { padding: 8px; border: 2px solid #ced4da; border-radius: 4px; }"
                            "QLineEdit:focus { border-color: #007bff; }");
    formLayout->addRow("📋 <b>Título:</b>", titleEdit);
    
    // Campo descrição
    descriptionEdit = new QTextEdit(this);
    descriptionEdit->setPlaceholderText("Descrição detalhada do evento (opcional)...");
    descriptionEdit->setMaximumHeight(80);
    descriptionEdit->setStyleSheet("QTextEdit { padding: 8px; border: 2px solid #ced4da; border-radius: 4px; }"
                                  "QTextEdit:focus { border-color: #007bff; }");
    formLayout->addRow("📝 <b>Descrição:</b>", descriptionEdit);
    
    // Data/hora início
    startDateTimeEdit = new QDateTimeEdit(QDateTime::currentDateTime(), this);
    startDateTimeEdit->setDisplayFormat("dd/MM/yyyy hh:mm");
    startDateTimeEdit->setMinimumHeight(35);
    startDateTimeEdit->setStyleSheet("QDateTimeEdit { padding: 8px; border: 2px solid #ced4da; border-radius: 4px; }"
                                    "QDateTimeEdit:focus { border-color: #007bff; }");
    formLayout->addRow("⏰ <b>Início:</b>", startDateTimeEdit);
    
    // Data/hora fim
    endDateTimeEdit = new QDateTimeEdit(QDateTime::currentDateTime().addSecs(3600), this);
    endDateTimeEdit->setDisplayFormat("dd/MM/yyyy hh:mm");
    endDateTimeEdit->setMinimumHeight(35);
    endDateTimeEdit->setStyleSheet("QDateTimeEdit { padding: 8px; border: 2px solid #ced4da; border-radius: 4px; }"
                                  "QDateTimeEdit:focus { border-color: #007bff; }");
    formLayout->addRow("🏁 <b>Fim:</b>", endDateTimeEdit);
    
    // Campo categoria
    categoryComboBox = new QComboBox(this);
    categoryComboBox->setMinimumHeight(35);
    categoryComboBox->setStyleSheet("QComboBox { padding: 8px; border: 2px solid #ced4da; border-radius: 4px; }"
                                   "QComboBox:focus { border-color: #007bff; }");
    
    // Carregar categorias disponíveis
    try {
        auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
        if (concreteService) {
            auto categories = concreteService->getAllCategories();
            categoryComboBox->addItem("Nenhuma categoria", -1);
            for (const auto& category : categories) {
                if (category) {
                    categoryComboBox->addItem(QString::fromStdString(category->getName()), category->getId());
                }
            }
        } else {
            categoryComboBox->addItem("⚠️ Serviço não suporta categorias", -1);
        }
    } catch (const std::exception& e) {
        categoryComboBox->addItem("❌ Erro ao carregar categorias", -1);
    }
    
    formLayout->addRow("🏷️ <b>Categoria:</b>", categoryComboBox);
    
    // Campo recorrência
    recurrenceComboBox = new QComboBox(this);
    recurrenceComboBox->setMinimumHeight(35);
    recurrenceComboBox->setStyleSheet("QComboBox { padding: 8px; border: 2px solid #ced4da; border-radius: 4px; }"
                                     "QComboBox:focus { border-color: #007bff; }");
    
    // Adicionar opções de recorrência
    recurrenceComboBox->addItem("Nenhuma (evento único)", 0);
    recurrenceComboBox->addItem("📅 Diária", 1);
    recurrenceComboBox->addItem("📅 Semanal", 2);
    recurrenceComboBox->addItem("📅 Mensal", 3);
    
    formLayout->addRow("🔄 <b>Recorrência:</b>", recurrenceComboBox);
    
    mainLayout->addLayout(formLayout);
    
    // ========== SEÇÃO DE PARTICIPANTES ==========
    QLabel* participantsLabel = new QLabel("👥 <b>Participantes:</b>");
    participantsLabel->setStyleSheet("font-size: 14px; margin-top: 10px;");
    mainLayout->addWidget(participantsLabel);
    
    // Layout horizontal para seleção de usuários
    QHBoxLayout* userSelectionLayout = new QHBoxLayout();
    
    // ComboBox para selecionar usuários
    userComboBox = new QComboBox(this);
    userComboBox->setMinimumHeight(35);
    userComboBox->setStyleSheet("QComboBox { padding: 8px; border: 2px solid #ced4da; border-radius: 4px; }"
                               "QComboBox:focus { border-color: #007bff; }");
    
    // Carregar usuários disponíveis
    try {
        // Cast para CalendarService concreto para acessar getAllUsers
        auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
        if (concreteService) {
            auto users = concreteService->getAllUsers();
            userComboBox->addItem("Selecione um usuário...", -1);
            for (const auto& user : users) {
                if (user) {
                    userComboBox->addItem(QString::fromStdString(user->getName()), user->getId());
                }
            }
        } else {
            userComboBox->addItem("⚠️ Serviço não suporta usuários", -1);
        }
    } catch (const std::exception& e) {
        // Se falhar, adiciona item de erro
        userComboBox->addItem("❌ Erro ao carregar usuários", -1);
    }
    
    // Botão para adicionar participante
    QPushButton* addParticipantBtn = new QPushButton("➕ Adicionar");
    addParticipantBtn->setMinimumHeight(35);
    addParticipantBtn->setStyleSheet("QPushButton { background-color: #28a745; color: white; border: none; border-radius: 4px; padding: 8px 16px; }"
                                    "QPushButton:hover { background-color: #218838; }"
                                    "QPushButton:pressed { background-color: #1e7e34; }");
    connect(addParticipantBtn, &QPushButton::clicked, this, &EventFormDialog::addParticipant);
    
    userSelectionLayout->addWidget(userComboBox, 1);
    userSelectionLayout->addWidget(addParticipantBtn);
    mainLayout->addLayout(userSelectionLayout);
    
    // Lista de participantes selecionados
    participantsList = new QListWidget(this);
    participantsList->setMaximumHeight(100);
    participantsList->setStyleSheet("QListWidget { border: 2px solid #ced4da; border-radius: 4px; }"
                                   "QListWidget::item { padding: 5px; }"
                                   "QListWidget::item:selected { background-color: #007bff; color: white; }");
    mainLayout->addWidget(participantsList);
    
    // Botão para remover participante
    QPushButton* removeParticipantBtn = new QPushButton("➖ Remover Selecionado");
    removeParticipantBtn->setStyleSheet("QPushButton { background-color: #dc3545; color: white; border: none; border-radius: 4px; padding: 8px 16px; }"
                                       "QPushButton:hover { background-color: #c82333; }"
                                       "QPushButton:pressed { background-color: #bd2130; }");
    connect(removeParticipantBtn, &QPushButton::clicked, this, &EventFormDialog::removeParticipant);
    mainLayout->addWidget(removeParticipantBtn);
    
    // Nota informativa
    QLabel* infoLabel = new QLabel(
        "💡 <i>Use a lista acima para adicionar participantes. O primeiro participante será o proprietário do evento.<br>"
        "🔍 <b>Dica:</b> Clique duas vezes em um participante para ver detalhes.</i>");
    infoLabel->setStyleSheet("color: #6c757d; font-size: 12px;");
    infoLabel->setWordWrap(true);
    mainLayout->addWidget(infoLabel);
    
    mainLayout->addStretch();
    
    // Buttons
    QDialogButtonBox* buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    
    auto okButton = buttonBox->button(QDialogButtonBox::Ok);
    auto cancelButton = buttonBox->button(QDialogButtonBox::Cancel);
    
    okButton->setText("✅ Criar Evento");
    cancelButton->setText("❌ Cancelar");
    
    okButton->setStyleSheet("QPushButton { background-color: #28a745; color: white; "
                           "padding: 10px 20px; border: none; border-radius: 4px; font-weight: bold; }"
                           "QPushButton:hover { background-color: #218838; }");
    cancelButton->setStyleSheet("QPushButton { background-color: #6c757d; color: white; "
                               "padding: 10px 20px; border: none; border-radius: 4px; }"
                               "QPushButton:hover { background-color: #545b62; }");
    
    connect(buttonBox, &QDialogButtonBox::accepted, this, &EventFormDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    
    mainLayout->addWidget(buttonBox);
    
    // Foco no título
    titleEdit->setFocus();
}

QString EventFormDialog::getTitle() const
{
    return titleEdit->text().trimmed();
}

QString EventFormDialog::getDescription() const
{
    return descriptionEdit->toPlainText().trimmed();
}

QDateTime EventFormDialog::getStartDateTime() const
{
    return startDateTimeEdit->dateTime();
}

QDateTime EventFormDialog::getEndDateTime() const
{
    return endDateTimeEdit->dateTime();
}

void EventFormDialog::accept()
{
    if (titleEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "⚠️ Campo Obrigatório", 
            "Por favor, insira um título para o evento.");
        titleEdit->setFocus();
        return;
    }
    
    if (startDateTimeEdit->dateTime() >= endDateTimeEdit->dateTime()) {
        QMessageBox::warning(this, "⚠️ Datas Inválidas", 
            "A data/hora de início deve ser anterior à data/hora de fim.");
        startDateTimeEdit->setFocus();
        return;
    }
    
    // Verificar se a data de início não é muito no passado
    QDateTime now = QDateTime::currentDateTime();
    if (startDateTimeEdit->dateTime() < now.addDays(-30)) {
        QMessageBox::warning(this, "⚠️ Data Muito Antiga", 
            "A data de início não pode ser anterior a 30 dias atrás.");
        startDateTimeEdit->setFocus();
        return;
    }
    
    QDialog::accept();
}

// Setters para pré-preencher campos na edição
void EventFormDialog::setTitle(const QString& title)
{
    titleEdit->setText(title);
}

void EventFormDialog::setDescription(const QString& description)
{
    descriptionEdit->setPlainText(description);
}

void EventFormDialog::setStartDateTime(const QDateTime& dateTime)
{
    startDateTimeEdit->setDateTime(dateTime);
}

void EventFormDialog::setEndDateTime(const QDateTime& dateTime)
{
    endDateTimeEdit->setDateTime(dateTime);
}

// Getter para categoria selecionada
int EventFormDialog::getSelectedCategoryId() const
{
    return categoryComboBox->currentData().toInt();
}

// Setter para pré-selecionar categoria (para edição)
void EventFormDialog::setCategoryId(int categoryId)
{
    for (int i = 0; i < categoryComboBox->count(); ++i) {
        if (categoryComboBox->itemData(i).toInt() == categoryId) {
            categoryComboBox->setCurrentIndex(i);
            break;
        }
    }
}

// Getter para tipo de recorrência selecionada
int EventFormDialog::getSelectedRecurrenceType() const
{
    return recurrenceComboBox->currentData().toInt();
}

// Setter para pré-selecionar recorrência (para edição)
void EventFormDialog::setRecurrenceType(int type)
{
    for (int i = 0; i < recurrenceComboBox->count(); ++i) {
        if (recurrenceComboBox->itemData(i).toInt() == type) {
            recurrenceComboBox->setCurrentIndex(i);
            break;
        }
    }
}

// Getter para participantes selecionados
std::vector<int> EventFormDialog::getSelectedParticipantIds() const
{
    std::vector<int> participantIds;
    for (int i = 0; i < participantsList->count(); ++i) {
        QListWidgetItem* item = participantsList->item(i);
        if (item) {
            int userId = item->data(Qt::UserRole).toInt();
            participantIds.push_back(userId);
        }
    }
    return participantIds;
}

// Setter para pré-selecionar participantes (para edição)
void EventFormDialog::setParticipants(const std::vector<int>& participantIds)
{
    participantsList->clear();
    
    try {
        // Cast para CalendarService concreto para acessar getAllUsers
        auto concreteService = std::dynamic_pointer_cast<CalendarService>(calendarService);
        if (!concreteService) return;
        
        auto users = concreteService->getAllUsers();
        for (int userId : participantIds) {
            // Encontrar usuário pelo ID
            for (const auto& user : users) {
                if (user && user->getId() == userId) {
                    QListWidgetItem* item = new QListWidgetItem(
                        QString("👤 %1 (ID: %2)").arg(QString::fromStdString(user->getName())).arg(userId));
                    item->setData(Qt::UserRole, userId);
                    item->setToolTip(QString("Usuário: %1\nID: %2").arg(QString::fromStdString(user->getName())).arg(userId));
                    participantsList->addItem(item);
                    break;
                }
            }
        }
    } catch (const std::exception& e) {
        // Ignore erros silenciosamente na pré-seleção
    }
}

// Adicionar participante à lista
void EventFormDialog::addParticipant()
{
    int selectedUserId = userComboBox->currentData().toInt();
    if (selectedUserId == -1) {
        QMessageBox::information(this, "Selecionar Participante", 
            "Por favor, selecione um usuário válido para adicionar.");
        return;
    }
    
    // Verificar se já está na lista
    for (int i = 0; i < participantsList->count(); ++i) {
        QListWidgetItem* item = participantsList->item(i);
        if (item && item->data(Qt::UserRole).toInt() == selectedUserId) {
            QMessageBox::information(this, "Participante Já Adicionado", 
                "Este usuário já está na lista de participantes.");
            return;
        }
    }
    
    // Adicionar à lista
    QString userName = userComboBox->currentText();
    QListWidgetItem* item = new QListWidgetItem(QString("👤 %1 (ID: %2)").arg(userName).arg(selectedUserId));
    item->setData(Qt::UserRole, selectedUserId);
    item->setToolTip(QString("Usuário: %1\nID: %2\nClique duplo para detalhes").arg(userName).arg(selectedUserId));
    participantsList->addItem(item);
    
    // Reset combo box
    userComboBox->setCurrentIndex(0);
}

// Remover participante da lista
void EventFormDialog::removeParticipant()
{
    QListWidgetItem* currentItem = participantsList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "Remover Participante", 
            "Selecione um participante para remover da lista.");
        return;
    }
    
    // Verificar se é o último participante
    if (participantsList->count() <= 1) {
        QMessageBox::warning(this, "❌ Ação Não Permitida", 
            "⚠️ <b>Não é possível remover o último participante!</b><br><br>"
            "Todo evento deve ter pelo menos um participante.<br>"
            "Para remover este participante, adicione outro primeiro.");
        return;
    }
    
    QString userName = currentItem->text().mid(2); // Remove "👤 "
    int result = QMessageBox::question(this, "Confirmar Remoção", 
        QString("Remover <b>%1</b> da lista de participantes?<br><br>"
               "<i>Restaram %2 participante(s) após esta remoção.</i>")
               .arg(userName).arg(participantsList->count() - 1),
        QMessageBox::Yes | QMessageBox::No);
    
    if (result == QMessageBox::Yes) {
        delete currentItem;
        QMessageBox::information(this, "✅ Participante Removido", 
            QString("Participante <b>%1</b> foi removido da lista.").arg(userName));
    }
}