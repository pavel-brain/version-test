#include <ver-test.h>

#ifdef APP_CONSOLE

#include <QDebug>
// #include <QTextStream>

int main(int argc, char* argv[])
{
    QTextStream out(stdout);

    qDebug() << APP_NAME " v" APP_VERSION;

    VersionTest::Result info = VersionTest::info();
    for (VersionTest::Result::const_iterator it = info.begin(); it != info.end(); it++)
    {
        // out << it->c_str() << Qt::endl;
        qDebug() << it->c_str();
    }

    return 0;
}

#else

#include <QApplication>
#include <QBoxLayout>
#include <QMainWindow>
#include <QPlainTextEdit>
#include <QPushButton>

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    QWidget w;
    w.setWindowTitle(APP_NAME " v" APP_VERSION);

    QVBoxLayout* main_layout = new QVBoxLayout(&w);
    QPlainTextEdit* text_log = new QPlainTextEdit(&w);
    main_layout->addWidget(text_log);

    QHBoxLayout* button_layout = new QHBoxLayout(&w);
    QPushButton* close_button = new QPushButton("Close", &w);
    QWidget::connect(close_button, &QPushButton::clicked, &w, &QWidget::close);
    button_layout->addStretch();
    button_layout->addWidget(close_button);
    button_layout->addStretch();
    main_layout->addLayout(button_layout);
    w.setLayout(main_layout);

    QFontMetrics fm(text_log->font());
    size_t total_width = 0;

    VersionTest::Result info = VersionTest::info();
    for (VersionTest::Result::const_iterator it = info.begin(); it != info.end(); it++)
    {
        text_log->appendPlainText(it->c_str());
        size_t w = fm.horizontalAdvance(it->c_str());
        if (w > total_width)
            total_width = w;
    }

    // fit log size
    size_t total_height = QFontMetrics(text_log->font()).height() * info.size();
    text_log->setMinimumHeight(total_height * 1.2);
    text_log->setMinimumWidth(total_width * 1.2);

    w.show();
    return a.exec();
}
#endif
