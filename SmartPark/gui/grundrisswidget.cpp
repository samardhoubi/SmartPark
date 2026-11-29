#include "grundrisswidget.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPolygonF>

#include <algorithm>

namespace {
const QColor FARBE_FAHRWEG(225, 225, 225);
const QColor FARBE_EINFAHRT(46, 204, 113);
const QColor FARBE_RAMPE(230, 126, 34);
const QColor FARBE_FREI(255, 255, 255);
const QColor FARBE_BELEGT(149, 165, 166);
const QColor FARBE_ZIEL(52, 152, 219);
const QColor FARBE_RAND(90, 90, 90);
const int MINDEST_FELD_GROESSE = 40;
const int ZIEL_AUFHELLUNG = 160;
const int SYMBOL_GROESSE = 14;

QString feldStil(const QColor& fuellung, const QColor& rand, int rand_breite)
{
    return QString("background-color: %1; border: %2px solid %3;")
    .arg(fuellung.name())
        .arg(rand_breite)
        .arg(rand.name());
}

QWidget* legendenEintrag(const QString& stil, int breite, int hoehe, const QString& text)
{
    auto* eintrag = new QWidget();
    auto* layout = new QHBoxLayout(eintrag);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);

    auto* symbol = new QLabel();
    symbol->setFixedSize(breite, hoehe);
    symbol->setStyleSheet(stil);
    layout->addWidget(symbol);
    layout->addWidget(new QLabel(text));
    return eintrag;
}
}

GrundrissWidget::GrundrissWidget()
    : QWidget(),
    pfad_{},
    ziel_stellplatz_(0),
    ebene_(0),
    belegte_stellplaetze_{}
{
    setMinimumSize(grundrissGroesse());
}

void GrundrissWidget::routeSetzen(const std::vector<RoutenPlanung::Feld>& pfad, int ziel_stellplatz)
{
    pfad_ = pfad;
    ziel_stellplatz_ = ziel_stellplatz;
    update();
}

void GrundrissWidget::ebeneSetzen(int ebene)
{
    ebene_ = ebene;
    update();
}

void GrundrissWidget::belegungSetzen(int stellplatz, bool belegt)
{
    if (belegt) {
        belegte_stellplaetze_.insert(stellplatz);
    } else {
        belegte_stellplaetze_.erase(stellplatz);
    }
    update();
}

QWidget* GrundrissWidget::legendeErstellen()
{
    auto* legende = new QWidget();
    auto* layout = new QHBoxLayout(legende);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(18);

    layout->addWidget(legendenEintrag(feldStil(FARBE_FREI, FARBE_RAND, 1),
                                      SYMBOL_GROESSE, SYMBOL_GROESSE, "frei"));
    layout->addWidget(legendenEintrag(feldStil(FARBE_BELEGT, FARBE_RAND, 1),
                                      SYMBOL_GROESSE, SYMBOL_GROESSE, "belegt"));
    layout->addWidget(legendenEintrag(feldStil(FARBE_ZIEL.lighter(ZIEL_AUFHELLUNG), FARBE_ZIEL, 2),
                                      SYMBOL_GROESSE, SYMBOL_GROESSE, "zugewiesen"));
    layout->addWidget(legendenEintrag(feldStil(FARBE_RAMPE, FARBE_RAMPE, 1),
                                      SYMBOL_GROESSE, SYMBOL_GROESSE, "Rampe"));
    layout->addWidget(legendenEintrag(QString("background-color: %1; border-radius: 2px;").arg(FARBE_ZIEL.name()),
                                      18, 4, "Route (A*)"));
    layout->addStretch();
    return legende;
}

QSize GrundrissWidget::sizeHint() const
{
    return grundrissGroesse();
}

// Mindestgroesse: jedes Feld des Grundrisses mindestens MINDEST_FELD_GROESSE Pixel
QSize GrundrissWidget::grundrissGroesse()
{
    const std::vector<std::string>& grundriss = RoutenPlanung::getGrundriss(0);
    const int spalten = static_cast<int>(grundriss.front().size());
    const int zeilen = static_cast<int>(grundriss.size());
    return QSize(spalten * MINDEST_FELD_GROESSE, zeilen * MINDEST_FELD_GROESSE);
}

void GrundrissWidget::paintEvent(QPaintEvent*)
{
    const std::vector<std::string>& grundriss = RoutenPlanung::getGrundriss(ebene_);
    const int spalten = static_cast<int>(grundriss.front().size());
    const int zeilen = static_cast<int>(grundriss.size());
    const double feld_groesse = std::min(width() / double(spalten), height() / double(zeilen));

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Ruft fuer jedes Feld der Ebene eine Zeichenfunktion auf; gleiche Nummerierung
    // wie in RoutenPlanung: Ebene 0 = 1..16, Ebene 1 = 17..32, Ebene 2 = 33..48
    const int pro_ebene = RoutenPlanung::getAnzahlStellplaetze() / RoutenPlanung::getAnzahlEbenen();
    const auto fuer_alle_felder = [&](const std::function<void(const QRectF&, char, int)>& zeichne) {
        int stellplatz = ebene_ * pro_ebene;
        for (int zeile = 0; zeile < zeilen; ++zeile) {
            for (int spalte = 0; spalte < spalten; ++spalte) {
                const char zeichen = grundriss[zeile][spalte];
                if (zeichen == 'P') {
                    ++stellplatz;
                }
                zeichne(QRectF(spalte * feld_groesse, zeile * feld_groesse, feld_groesse, feld_groesse),
                        zeichen, stellplatz);
            }
        }
    };

    // Reihenfolge: Felder, dann Route, dann Beschriftung (damit die Route nichts verdeckt)
    fuer_alle_felder([&](const QRectF& rechteck, char zeichen, int stellplatz) {
        feldZeichnen(painter, rechteck, zeichen, stellplatz);
    });
    routeZeichnen(painter, feld_groesse);
    fuer_alle_felder([&](const QRectF& rechteck, char zeichen, int stellplatz) {
        beschriftungZeichnen(painter, rechteck, zeichen, stellplatz);
    });
}

void GrundrissWidget::feldZeichnen(QPainter& painter, const QRectF& rechteck,
                                   char zeichen, int stellplatz) const
{
    if (zeichen == 'E') {
        painter.fillRect(rechteck, FARBE_EINFAHRT);
        return;
    }
    if (zeichen == 'R') {
        painter.fillRect(rechteck, FARBE_RAMPE);
        return;
    }
    if (zeichen != 'P') {
        painter.fillRect(rechteck, FARBE_FAHRWEG);
        return;
    }

    QColor farbe = FARBE_FREI;
    if (belegte_stellplaetze_.count(stellplatz) > 0) {
        farbe = FARBE_BELEGT;
    } else if (stellplatz == ziel_stellplatz_) {
        farbe = FARBE_ZIEL.lighter(ZIEL_AUFHELLUNG);
    }
    const QRectF innen = rechteck.adjusted(2, 2, -2, -2);
    painter.fillRect(innen, farbe);
    painter.setPen(QPen(stellplatz == ziel_stellplatz_ ? FARBE_ZIEL : FARBE_RAND,
                        stellplatz == ziel_stellplatz_ ? 3 : 1));
    painter.drawRect(innen);
}

void GrundrissWidget::beschriftungZeichnen(QPainter& painter, const QRectF& rechteck,
                                           char zeichen, int stellplatz) const
{
    if (zeichen == 'E' || zeichen == 'R') {
        painter.setPen(Qt::white);
        painter.drawText(rechteck, Qt::AlignCenter, zeichen == 'E' ? "E" : "R");
    } else if (zeichen == 'P') {
        painter.setPen(stellplatz == ziel_stellplatz_ ? Qt::white : Qt::black);
        painter.drawText(rechteck, Qt::AlignCenter, QString::number(stellplatz));
    }
}

void GrundrissWidget::routeZeichnen(QPainter& painter, double feld_groesse) const
{
    QPolygonF linie;
    for (const RoutenPlanung::Feld& feld : pfad_) {
        if (feld.ebene == ebene_) {
            linie << QPointF((feld.spalte + 0.5) * feld_groesse, (feld.zeile + 0.5) * feld_groesse);
        }
    }
    if (linie.isEmpty()) {
        return;
    }

    painter.setPen(QPen(FARBE_ZIEL, 4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawPolyline(linie);
    if (pfad_.back().ebene == ebene_) {
        painter.setBrush(FARBE_ZIEL);
        painter.drawEllipse(linie.last(), 13, 13);  // Zielpunkt, die Nummer steht weiss darauf
    }
}