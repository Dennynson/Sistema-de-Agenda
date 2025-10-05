#include <QApplication>
#include <QStyleFactory>
#include <QDir>
#include <QMessageBox>
#include <iostream>
#include <memory>
#include "gui/MainWindow.h"
#include "persistence/CalendarService.h"
#include "persistence/FileEventRepository.h"
#include "persistence/FileUserRepository.h"
#include "persistence/FileCategoryRepository.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Configurações da aplicação
    app.setApplicationName("Sistema de Agenda");
    app.setApplicationVersion("3.0.0");
    app.setOrganizationName("Projeto POO");
    
    // Configurar estilo moderno
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // Criar diretório de dados se não existir
    QDir dataDir("data");
    if (!dataDir.exists()) {
        if (!dataDir.mkpath(".")) {
            QMessageBox::critical(nullptr, "Erro", 
                "Não foi possível criar o diretório 'data'.\n"
                "Verifique as permissões e tente novamente.");
            return 1;
        }
        std::cout << "Diretório 'data' criado para persistência." << std::endl;
    }
    
    try {
        // Inicializar backend
        auto categoryRepo = std::make_shared<FileCategoryRepository>("data/categories.json");
        auto userRepo = std::make_shared<FileUserRepository>("data/users.json");
        auto eventRepo = std::make_shared<FileEventRepository>("data/events.json", userRepo, categoryRepo);
        auto calendarService = std::make_shared<CalendarService>(eventRepo, categoryRepo, userRepo);
        
        // Criar e exibir janela principal
        MainWindow window(calendarService);
        window.show();
        
        // Mensagem de sucesso no console
        std::cout << "\n=== SISTEMA DE AGENDA - GUI INICIADO ===" << std::endl;
        std::cout << "Versão: 3.0.0" << std::endl;
        std::cout << "Framework: Qt6" << std::endl;
        std::cout << "Persistência: Arquivos JSON (pasta 'data/')" << std::endl;
        std::cout << "========================================\n" << std::endl;
        
        return app.exec();
        
    } catch (const std::exception& e) {
        QMessageBox::critical(nullptr, "Erro Fatal", 
            QString("Erro ao inicializar a aplicação:\n%1").arg(e.what()));
        std::cerr << "Erro fatal: " << e.what() << std::endl;
        return 1;
    }
}