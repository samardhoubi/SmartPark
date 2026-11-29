#include "parkhausfenster.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    ParkhausFenster fenster;
    fenster.resize(1200, 650);
    fenster.show();

    return app.exec();
}
