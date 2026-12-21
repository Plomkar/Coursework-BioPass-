#include "ui/logindialog.h"
#include "ui/mainwindow.h"
#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("BioPass");
    app.setOrganizationName("BioPass");
    app.setStyle("Fusion");
    app.setStyleSheet(
        "QWidget { font-family: 'Segoe UI', sans-serif; font-size: 10pt; color: #172033; }"
        "QMainWindow, QDialog { background: #f4f6fb; }"
        "QLabel#pageTitle { font-size: 22pt; font-weight: 700; color: #172033; padding: 8px 0; }"
        "QLabel#loginTitle { font-size: 28pt; font-weight: 800; color: #2457d6; padding-top: 12px; }"
        "QLabel#muted { color: #718096; }"
        "QLineEdit, QComboBox, QDateEdit { background: white; color: #172033; border: 1px solid #d8deea; border-radius: 8px; padding: 9px; min-height: 20px; }"
        "QPushButton { background: white; border: 1px solid #d8deea; border-radius: 8px; padding: 9px 14px; }"
        "QPushButton:hover { background: #edf2ff; }"
        "QPushButton#primaryButton { background: #2859d8; color: white; border: none; font-weight: 600; }"
        "QTableWidget { background: white; border: 1px solid #e0e5ef; border-radius: 10px; gridline-color: #edf0f5; }"
        "QHeaderView::section { background: #edf1f8; border: none; padding: 10px; font-weight: 600; }"
    );
    LoginDialog login;
    if (login.exec() != QDialog::Accepted) return 0;
    MainWindow window(login.currentLogin());
    window.show();
    return app.exec();
}
