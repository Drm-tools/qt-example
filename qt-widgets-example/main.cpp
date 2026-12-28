#include <QApplication>
#include <QLabel>
#include <QWidget>
#include <QVBoxLayout>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Create main window widget
    QWidget window;
    window.setWindowTitle("Qt6 Widgets - Hello World");
    window.resize(300, 150);

    // Create a label
    QLabel *label = new QLabel("Hello World", &window);
    label->setAlignment(Qt::AlignCenter);

    // Layout to center the label
    QVBoxLayout *layout = new QVBoxLayout(&window);
    layout->addWidget(label);

    // Show the window
    window.show();

    // Run the application loop
    return app.exec();
}
