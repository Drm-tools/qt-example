#include "qpaintercontainer.h"

#include <QApplication>
#include <QPaintEvent>
#include <QPainter>
#include <QResizeEvent>
#include <QWidget>
#include <QMouseEvent>
#include <QDebug>
#include <litehtml.h>

// A window that shows one HTML document.
class HtmlWidget : public QWidget
{
public:
    explicit HtmlWidget(
      const char *home,
      const char *one,
      const char *two
    ): a(home), b(one), c(two)
    {
        m_container.setViewportSize(QSize(640, 480));
        m_document = litehtml::document::createFromString(home, &m_container);
        // QObject::connect(&m_container, &QPainterContainer::onLinkClicked, this, &HtmlWidget::loadLink);
        resize(640, 480);
        m_container.onLinkClicked = [this](const QUrl &url) {
              QMetaObject::invokeMethod(this, [this, url] {
                // build your HTML based on url
                const std::string html =
                    "<p>You clicked " +
              url.toString().toHtmlEscaped().toStdString() + "</p>";

                m_document = litehtml::document::createFromString(
            html.c_str(), &m_container);
                m_document->render(width());
                update();  // Qt will call paintEvent
            }
    }, Qt::QueuedConnection);
};

protected:
    // Qt calls this when the window changes size: redo the layout.
    void resizeEvent(QResizeEvent *) override
    {
        m_container.setViewportSize(size());
        m_document->media_changed();
        m_document->render(width());
    }

    // Qt calls this when the window needs drawing.
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), Qt::white);

        litehtml::position clip(0, 0, width(), height());
        m_document->draw(reinterpret_cast<litehtml::uint_ptr>(&painter),
                         0, 0, &clip);
    }

    void loadLink(QUrl link)
    {
        m_document = litehtml::document::createFromString(b, &m_container);
    }

    void mousePressEvent(QMouseEvent *e) override
    {
    const auto p = e->position();
    litehtml::position::vector boxes;
    m_document->on_lbutton_down(p.x(), p.y(), p.x(), p.y(), boxes);
    update();
    }

    void mouseReleaseEvent(QMouseEvent *e) override
    {
    const auto p = e->position();
    litehtml::position::vector boxes;
    m_document->on_lbutton_up(p.x(), p.y(), p.x(), p.y(), boxes);
    update();
    }

private:
    // Order matters: the document uses the container, even while being destroyed.
    QPainterContainer m_container;
    litehtml::document::ptr m_document;
    const char *a, *b, *c;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    const char *home =
        "<html><body>"
        "<h1>Hello, litehtml</h1>"
        "<p>This is <b>bold</b>, <i>italic</i> and "
        "<span style='color: red'>red</span> text.</p>"
        "<ul><li><a href='one.html'>One</a></li><li><a href='two.html'>Two</a></li></ul>"
        "</body></html>";

     const char *one =
        "<html><body>"
        "<h1>Hello, One</h1>"
        "<p>This is <b>bold</b>, <i>italic</i>"
        "</body></html>";

     const char *two =
        "<html><body>"
        "<h1>Hello, One</h1>"
        "<p>This is <b>bold</b>, <i>italic</i>"
        "</body></html>";

    HtmlWidget window(home, one, two);
    window.show();

    return app.exec();
}
