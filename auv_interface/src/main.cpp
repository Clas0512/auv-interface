#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    app.setApplicationName("AUV Interface");
    app.setOrganizationName("AUV Team");
    
    MainWindow window;
    window.show();
    
    return app.exec();
}
