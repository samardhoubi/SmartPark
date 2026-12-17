#include "grundrisswidget.h"
#include "parkhaus.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPolygonF>
#include <QWheelEvent>

#include <algorithm>

namespace {
const QColor FARBE_FAHRWEG(225, 225, 225);
const QColor FARBE_EINFAHRT(46, 204, 113);
const QColor FARBE_AUSFAHRT(231, 76, 60);
const QColor FARBE_RAMPE(230, 126, 34);
const QColor FARBE_PLATZ(255, 255, 255);
const QColor FARBE_RESERVIERT(214, 245, 224);
const QColor FARBE_ALARM(231, 76, 60);
const QColor FARBE_RAND(90, 90, 90);
const QColor FARBE_ROUTE(52, 152, 219);
const QColor FARBE_FAHRZEUG(52, 73, 94);
const QColor FARBE_AUSWAHL(41, 128, 185);
const QColor LED_AUS(120, 120, 120);
const QColor LED_GRUEN(46, 204, 113);
const QColor LED_ROT(231, 76, 60);

const int MINDEST_FELD_GROESSE = 64;
const int BLINK_MS = 400;
const int SYMBOL_GROESSE = 14;

QColor ledFarbe(LEDFarbe farbe)
{
    switch (farbe) {
    case LEDFarbe::Gruen:
        return LED_GRUEN;
    case LEDFarbe::Rot:
        return LED_ROT;
    case LEDFarbe::Gelb:
        return QColor(241, 196, 15);
    case LEDFarbe::Aus:
        return LED_AUS;
    }
    return LED_AUS;
}

QString feldStil(const QColor& fuellung, const QColor& rand)
{
    return QString("background-color: %1; border: 1px solid %2;").arg(fuellung.name(), rand.name());
}

QWidget* legendenEintrag(const QString& stil, const QString& text)
{
    auto* eintrag = new QWidget();
    auto* layout = new QHBoxLayout(eintrag);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);
    auto* symbol = new QLabel();
    symbol->setFixedSize(SYMBOL_GROESSE, SYMBOL_GROESSE);
    symbol->setStyleSheet(stil);
    layout->addWidget(symbol);
    layout->addWidget(new QLabel(text));
    return eintrag;
}
}

GrundrissWidget::GrundrissWidget(Parkhaus& parkhaus)
    : QWidget(),
    parkhaus_(parkhaus),
    pfad_{},
    ebene_(0),
    ausgewaehlt_(KEIN_STELLPLATZ),
    blink_an_(false),
    blink_timer_()
{
    setMinimumSize(grundrissGroesse());
    connect(&blink_timer_, &QTimer::timeout, this, &GrundrissWidget::blinken);
    blink_timer_.start(BLINK_MS);
}

void GrundrissWidget::ebeneSetzen(int ebene)
{
    ebene_ = ebene;
    update();
}

void GrundrissWidget::auswahlSetzen(int stellplatz)
{
    ausgewaehlt_ = stellplatz;
    update();
}

int GrundrissWidget::ebeneVon(int stellplatz)
{
    const int pro_ebene = RoutenPlanung::getAnzahlStellplaetze() / RoutenPlanung::getAnzahlEbenen();
    return (stellplatz - 1) / pro_ebene;
}

void GrundrissWidget::wheelEvent(QWheelEvent* event)
{
    const int schritt = event->angleDelta().y() > 0 ? 1 : -1;
    const int neue_ebene = std::clamp(ebene_ + schritt, 0, RoutenPlanung::getAnzahlEbenen() - 1);
    if (neue_ebene != ebene_) {
        ebeneSetzen(neue_ebene);
        emit ebeneGewechselt(neue_ebene);
    }
    event->accept();
}

void GrundrissWidget::routeSetzen(const std::vector<RoutenPlanung::Feld>& pfad)
{
    pfad_ = pfad;
    update();
}

void GrundrissWidget::routeLoeschen()
{
    pfad_.clear();
    update();
}

void GrundrissWidget::blinken()
{
    blink_an_ = !blink_an_;
    update();
}

QSize GrundrissWidget::sizeHint() const
{
    return grundrissGroesse();
}

QSize GrundrissWidget::grundrissGroesse()
{
    const std::vector<std::string>& grundriss = RoutenPlanung::getGrundriss(0);
    return QSize(static_cast<int>(grundriss.front().size()) * MINDEST_FELD_GROESSE,
                 static_cast<int>(grundriss.size()) * MINDEST_FELD_GROESSE);
}

double GrundrissWidget::feldGroesse() const
{
    const std::vector<std::string>& grundriss = RoutenPlanung::getGrundriss(ebene_);
    return std::min(width() / static_cast<double>(grundriss.front().size()),
                    height() / static_cast<double>(grundriss.size()));
}

// Gleiche Nummerierung wie in RoutenPlanung: zeilenweise, 16 Plaetze je Ebene.
int GrundrissWidget::stellplatzNummer(int zeile, int spalte) const
{
    const std::vector<std::string>& grundriss = RoutenPlanung::getGrundriss(ebene_);
    if (grundriss[static_cast<std::size_t>(zeile)][static_cast<std::size_t>(spalte)] != 'P') {
        return KEIN_STELLPLATZ;
    }
    int nummer = ebene_ * RoutenPlanung::getAnzahlStellplaetze() / RoutenPlanung::getAnzahlEbenen();
    for (int z = 0; z <= zeile; ++z) {
        const int bis = z == zeile ? spalte : static_cast<int>(grundriss[static_cast<std::size_t>(z)].size()) - 1;
        for (int s = 0; s <= bis; ++s) {
            nummer += grundriss[static_cast<std::size_t>(z)][static_cast<std::size_t>(s)] == 'P' ? 1 : 0;
        }
    }
    return nummer;
}

void GrundrissWidget::paintEvent(QPaintEvent*)
{
    const std::vector<std::string>& grundriss = RoutenPlanung::getGrundriss(ebene_);
    const double groesse = feldGroesse();
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    for (int zeile = 0; zeile < static_cast<int>(grundriss.size()); ++zeile) {
        for (int spalte = 0; spalte < static_cast<int>(grundriss.front().size()); ++spalte) {
            const QRectF rechteck(spalte * groesse, zeile * groesse, groesse, groesse);
            const char zeichen = grundriss[static_cast<std::size_t>(zeile)][static_cast<std::size_t>(spalte)];
            feldZeichnen(painter, rechteck, zeichen);
        }
    }
    routeZeichnen(painter, groesse);
    for (int zeile = 0; zeile < static_cast<int>(grundriss.size()); ++zeile) {
        for (int spalte = 0; spalte < static_cast<int>(grundriss.front().size()); ++spalte) {
            const int stellplatz = stellplatzNummer(zeile, spalte);
            if (stellplatz != KEIN_STELLPLATZ) {
                stellplatzZeichnen(painter, QRectF(spalte * groesse, zeile * groesse, groesse, groesse), stellplatz);
            }
        }
    }
}

void GrundrissWidget::feldZeichnen(
    QPainter& painter,
    const QRectF& rechteck,
    char zeichen) const
{
    QColor farbe = FARBE_FAHRWEG;

    if (zeichen == 'E')
        farbe = FARBE_EINFAHRT;
    else if (zeichen == 'R')
        farbe = FARBE_RAMPE;
    else if (zeichen == 'A')
        farbe = FARBE_AUSFAHRT;

    painter.fillRect(rechteck, farbe);

    if (zeichen == 'E' || zeichen == 'R' || zeichen == 'A')
    {
        painter.setPen(Qt::white);

        QString text = "A";
        if (zeichen == 'E') text = "E";
        if (zeichen == 'R') text = "R";

        painter.drawText(rechteck, Qt::AlignCenter, text);
    }
}

void GrundrissWidget::stellplatzZeichnen(QPainter& painter, const QRectF& rechteck, int stellplatz) const
{
    PraesenzSensor& sensor = parkhaus_.getPraesenzSensor(stellplatz);
    const ParkplatzVerwaltung& plaetze = parkhaus_.getVerwaltung().getParkplatzVerwaltung();
    const QRectF innen = rechteck.adjusted(3, 3, -3, -3);

    QColor fuellung = plaetze.getStatus(stellplatz) == StellplatzStatus::Reserviert ? FARBE_RESERVIERT : FARBE_PLATZ;
    if (sensor.istAlarmAktiv() && blink_an_) {
        fuellung = FARBE_ALARM;
    }
    painter.setPen(sensor.istAlarmAktiv() ? QPen(FARBE_ALARM, 4) : QPen(FARBE_RAND, 1.5));
    painter.setBrush(fuellung);
    painter.drawRect(innen);

    const double led_radius = innen.width() * 0.08;
    painter.setPen(QPen(QColor(40, 40, 40), 1));
    const bool led_dunkel = sensor.LEDBlinkt() && !blink_an_;
    const double radius = sensor.LEDBlinkt() ? led_radius * 1.4 : led_radius;
    painter.setPen(sensor.LEDBlinkt() ? QPen(Qt::white, 2) : QPen(QColor(40, 40, 40), 1));
    painter.setBrush(led_dunkel ? QColor(70, 20, 20) : ledFarbe(sensor.getLEDFarbe()));
    painter.drawEllipse(QPointF(innen.left() + led_radius + 3, innen.top() + led_radius + 3), radius, radius);

    QFont schrift = painter.font();
    schrift.setPointSizeF(std::max(6.0, innen.height() * 0.13));
    painter.setFont(schrift);
    painter.setPen(Qt::black);
    painter.drawText(innen.adjusted(0, 1, -4, 0), Qt::AlignTop | Qt::AlignRight, QString::number(stellplatz));

    if (stellplatz == ausgewaehlt_) {
        painter.setPen(QPen(FARBE_AUSWAHL, 5));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(rechteck.adjusted(1, 1, -1, -1));
    }

    const std::string& geparkt = plaetze.getGeparktesKennzeichen(stellplatz);
    if (!geparkt.empty()) {
        fahrzeugZeichnen(painter, innen, QString::fromStdString(geparkt));
    } else if (plaetze.getStatus(stellplatz) == StellplatzStatus::Reserviert) {
        painter.setPen(QColor(30, 130, 76));
        painter.drawText(innen.adjusted(2, 0, -2, -3), Qt::AlignBottom | Qt::AlignHCenter,
                         QString::fromStdString(plaetze.getReserviertFuer(stellplatz)));
    }
}

void GrundrissWidget::fahrzeugZeichnen(QPainter& painter, const QRectF& rechteck, const QString& kennzeichen) const
{
    const QRectF karosserie(rechteck.left() + rechteck.width() * 0.22, rechteck.top() + rechteck.height() * 0.22,
                            rechteck.width() * 0.56, rechteck.height() * 0.5);
    painter.setPen(Qt::NoPen);
    painter.setBrush(FARBE_FAHRZEUG);
    painter.drawRoundedRect(karosserie, 5, 5);
    painter.setBrush(QColor(200, 225, 245));
    painter.drawRect(karosserie.adjusted(4, karosserie.height() * 0.15, -4, -karosserie.height() * 0.6));

    const QRectF schild(rechteck.left() + 2, rechteck.bottom() - rechteck.height() * 0.24,
                        rechteck.width() - 4, rechteck.height() * 0.2);
    painter.setPen(QPen(Qt::black, 0.8));
    painter.setBrush(Qt::white);
    painter.drawRect(schild);
    QFont schrift = painter.font();
    schrift.setPointSizeF(std::max(5.0, schild.height() * 0.55));
    schrift.setBold(true);
    painter.setFont(schrift);
    painter.drawText(schild, Qt::AlignCenter, kennzeichen);
    schrift.setBold(false);
    painter.setFont(schrift);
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
    painter.setPen(QPen(FARBE_ROUTE, 5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawPolyline(linie);
}

void GrundrissWidget::mousePressEvent(QMouseEvent* event)
{
    const double groesse = feldGroesse();
    const std::vector<std::string>& grundriss = RoutenPlanung::getGrundriss(ebene_);
    const int spalte = static_cast<int>(event->position().x() / groesse);
    const int zeile = static_cast<int>(event->position().y() / groesse);
    const bool im_grundriss = zeile >= 0 && zeile < static_cast<int>(grundriss.size())
                              && spalte >= 0 && spalte < static_cast<int>(grundriss.front().size());
    if (im_grundriss && stellplatzNummer(zeile, spalte) != KEIN_STELLPLATZ) {
        emit stellplatzAngeklickt(stellplatzNummer(zeile, spalte));
    }
}

QWidget* GrundrissWidget::legendeErstellen()
{
    auto* legende = new QWidget();
    auto* layout = new QHBoxLayout(legende);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(16);
    layout->addWidget(legendenEintrag(feldStil(LED_AUS, FARBE_RAND), "LED aus = frei"));
    layout->addWidget(legendenEintrag(feldStil(LED_GRUEN, FARBE_RAND), "LED gruen = reserviert"));
    layout->addWidget(legendenEintrag(feldStil(LED_ROT, FARBE_RAND), "LED rot = belegt"));
    layout->addWidget(legendenEintrag(feldStil(FARBE_ALARM, FARBE_ALARM), "blinkt = Falschparker (Alarm)"));
    layout->addWidget(legendenEintrag(feldStil(FARBE_RAMPE, FARBE_RAMPE), "Rampe"));
    layout->addWidget(legendenEintrag(QString("background-color: %1;").arg(FARBE_ROUTE.name()), "Route (A*)"));
    layout->addStretch();
    return legende;
}
