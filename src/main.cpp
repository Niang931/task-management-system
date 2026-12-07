#include <QApplication>
#include <QMainWindow>
#include <QLabel>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;

    window.setWindowTitle("Task Manager");
    window.resize(800, 500);

    QLabel *label = new QLabel("Welcome to Task Manager");

    label->setAlignment(Qt::AlignCenter);

    window.setCentralWidget(label);

    window.show();

    return app.exec();
}
