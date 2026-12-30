#include <QApplication>
#include "litehtmlwidget.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    const char *home =
        "<html><body>"
        "<h1>Hello, litehtml</h1>"
        "<img src='logo'>missing logo</img>"
        "<p>This is <b>bold</b>, <i>italic</i> and "
        "<span style='color: red'>red</span> text.</p>"
        "<ul><li><a href='one.html'>One</a></li><li><a href='two.html'>Two</a></li></ul>"
        "</body></html>";

    const char *one =
        "<html><body>"
        "<h1>Hello, One</h1>"
        "<p>This is <b>bold</b>, <i>italic</i>"
        "<a href='two.html'>Two</a>"
        "</body></html>";

    const char *two =
        "<html><body>"
        "<h1>Hello, Two</h1>"
        "<p>This is <b>bold</b>, <i>italic</i>"
        "</body></html>";

    LiteHtmlWidget window(home);
    window.setPage(QUrl("one.html"), one);
    window.setPage(QUrl("two.html"), two);
    QImage logo(64, 64, QImage::Format_ARGB32);
    logo.fill(Qt::blue);
    window.setImage(QUrl("logo"), logo);
    window.show();

    return app.exec();
}
