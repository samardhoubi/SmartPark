#include "leitstandfenster.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    const int BREITE = 1400;
    const int HOEHE = 780;

    QApplication app(argc, argv);
    LeitstandFenster leitstand;
    leitstand.resize(BREITE, HOEHE);
    leitstand.show();
    return app.exec();
}
