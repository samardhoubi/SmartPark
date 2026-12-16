#include "zufahrtwidget.h"

#include <QPainter>
#include <QPolygonF>

#include <algorithm>
#include <cmath>

namespace {
const double BREITE = 1000.0;
const double HOEHE = 430.0;

const double AUSFAHRT_OBEN = 60.0;
const double INSEL_OBEN = 160.0;
const double INSEL_UNTEN = 230.0;
const double EINFAHRT_UNTEN = 330.0;
const double INSEL_LINKS = 250.0;
const double INSEL_RECHTS = 760.0;
const double PARKHAUS_X = 840.0;

const double AUTO_LAENGE = 150.0;
const double AUTO_BREITE = 66.0;
const double SCHRANKEN_LAENGE = 98.0;
const double SCHLEIFE_RAND = 12.0;
const double SCHLIESSSCHLEIFE_BREITE = 140.0;
const double EINFAHRT_SCHLIESSSCHLEIFE_X = 630.0;
const double AUSFAHRT_SCHLIESSSCHLEIFE_X = 130.0;

const int ANIMATION_MS = 30;
const double AUTO_SCHRITT = 9.0;
const double WINKEL_SCHRITT = 3.0;
const double WINKEL_OFFEN = 88.0;
const double GRAD_ZU_BOGENMASS = 3.14159265358979 / 180.0;
const double HOEHE_X = 0.45;
const double HOEHE_Y = 0.8;

const double EINFAHRT_HALT = 320.0;
const double TICKETAUTOMAT_X = 395.0;
const double EINFAHRT_KAMERA_X = 560.0;
const double EINFAHRT_SCHRANKE_X = 600.0;

const double AUSFAHRT_HALT = 420.0;
const double BEZAHLAUTOMAT_X = 455.0;
const double AUSFAHRT_KAMERA_X = 340.0;
const double AUSFAHRT_SCHRANKE_X = 300.0;

const QColor FARBE_ASPHALT(70, 74, 82);
const QColor FARBE_INSEL(200, 200, 195);
const QColor FARBE_GRUEN(196, 222, 180);
const QColor FARBE_GERAET(44, 62, 80);
}

ZufahrtWidget::ZufahrtWidget()
    : QWidget(),
      einfahrt_{+1, (INSEL_UNTEN + EINFAHRT_UNTEN) / 2, EINFAHRT_HALT, -AUTO_LAENGE - 20, EINFAHRT_SCHRANKE_X,
                EINFAHRT_KAMERA_X, EINFAHRT_SCHLIESSSCHLEIFE_X, "", "", false, -AUTO_LAENGE - 20, 0.0, false,
                false, false, true},
      ausfahrt_{-1, (AUSFAHRT_OBEN + INSEL_OBEN) / 2, AUSFAHRT_HALT, PARKHAUS_X, AUSFAHRT_SCHRANKE_X,
                AUSFAHRT_KAMERA_X, AUSFAHRT_SCHLIESSSCHLEIFE_X, "", "", false, PARKHAUS_X, 0.0, false,
                false, false, true},
      ticket_bereit_(false),
      display_text_(""),
      scanner_led_(Qt::darkGray),
      anzeige_text_(""),
      animation_timer_()
{
    setMinimumSize(static_cast<int>(BREITE * 0.8), static_cast<int>(HOEHE * 0.8));
    connect(&animation_timer_, &QTimer::timeout, this, &ZufahrtWidget::animationsSchritt);
    animation_timer_.start(ANIMATION_MS);
}

QSize ZufahrtWidget::sizeHint() const
{
    return QSize(static_cast<int>(BREITE), static_cast<int>(HOEHE));
}

void ZufahrtWidget::spurSetzen(Spur& spur, const QString& kennzeichen, bool schranke_offen, bool sensor_aktiv,
                               bool schliess_aktiv, bool kennzeichen_lesbar)
{
    if (kennzeichen != spur.kennzeichen) {
        if (!spur.kennzeichen.isEmpty()) {
            spur.abfahrendes_kennzeichen = spur.kennzeichen;
            spur.wendet = !schranke_offen;
        }
        if (!kennzeichen.isEmpty()) {
            spur.auto_x = spur.start_x;
        }
        spur.kennzeichen = kennzeichen;
    }
    spur.schranke_offen = schranke_offen;
    spur.sensor_aktiv = sensor_aktiv;
    spur.schliess_aktiv = schliess_aktiv;
    spur.kennzeichen_lesbar = kennzeichen_lesbar;
}

void ZufahrtWidget::einfahrtSetzen(const QString& kennzeichen, bool schranke_offen, bool sensor_aktiv,
                                   bool schliess_aktiv, bool kennzeichen_lesbar, bool ticket_bereit)
{
    spurSetzen(einfahrt_, kennzeichen, schranke_offen, sensor_aktiv, schliess_aktiv, kennzeichen_lesbar);
    ticket_bereit_ = ticket_bereit;
    update();
}

void ZufahrtWidget::ausfahrtSetzen(const QString& kennzeichen, bool schranke_offen, bool sensor_aktiv,
                                   bool schliess_aktiv, bool kennzeichen_lesbar, const QString& display_text,
                                   const QColor& scanner_led)
{
    spurSetzen(ausfahrt_, kennzeichen, schranke_offen, sensor_aktiv, schliess_aktiv, kennzeichen_lesbar);
    display_text_ = display_text;
    scanner_led_ = scanner_led;
    update();
}

void ZufahrtWidget::anzeigetafelSetzen(const QString& text)
{
    anzeige_text_ = text;
    update();
}

void ZufahrtWidget::spurBewegen(Spur& spur)
{
    const double ziel_winkel = spur.schranke_offen ? WINKEL_OFFEN : 0.0;
    if (spur.schranken_winkel < ziel_winkel) {
        spur.schranken_winkel = std::min(spur.schranken_winkel + WINKEL_SCHRITT, ziel_winkel);
    } else if (spur.schranken_winkel > ziel_winkel) {
        spur.schranken_winkel = std::max(spur.schranken_winkel - WINKEL_SCHRITT, ziel_winkel);
    }

    const double schritt = spur.richtung * AUTO_SCHRITT;
    if (!spur.kennzeichen.isEmpty()) {
        const bool noch_unterwegs = spur.richtung > 0 ? spur.auto_x < spur.halteposition
                                                      : spur.auto_x > spur.halteposition;
        if (noch_unterwegs) {
            spur.auto_x = spur.richtung > 0 ? std::min(spur.auto_x + schritt, spur.halteposition)
                                            : std::max(spur.auto_x + schritt, spur.halteposition);
        }
        return;
    }
    if (spur.abfahrendes_kennzeichen.isEmpty()) {
        return;
    }
    const int fahrtrichtung = spur.wendet ? -spur.richtung : spur.richtung;
    spur.auto_x += fahrtrichtung * AUTO_SCHRITT;
    const bool weg = fahrtrichtung > 0 ? spur.auto_x > PARKHAUS_X + AUTO_LAENGE : spur.auto_x < -AUTO_LAENGE;
    if (weg) {
        spur.abfahrendes_kennzeichen.clear();
        spur.auto_x = spur.start_x;
    }
}

void ZufahrtWidget::animationsSchritt()
{
    spurBewegen(einfahrt_);
    spurBewegen(ausfahrt_);
    update();
}

void ZufahrtWidget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const double massstab = std::min(width() / BREITE, height() / HOEHE);
    painter.translate((width() - BREITE * massstab) / 2, (height() - HOEHE * massstab) / 2);
    painter.scale(massstab, massstab);

    umgebungZeichnen(painter);
    spurZeichnen(painter, ausfahrt_);
    spurZeichnen(painter, einfahrt_);
    parkhausZeichnen(painter);
    schrankeZeichnen(painter, ausfahrt_);
    schrankeZeichnen(painter, einfahrt_);
    ticketautomatZeichnen(painter);
    bezahlautomatZeichnen(painter);
    kameraZeichnen(painter, ausfahrt_, INSEL_OBEN + 8);
    kameraZeichnen(painter, einfahrt_, INSEL_UNTEN - 8);
    anzeigetafelZeichnen(painter);
}

void ZufahrtWidget::umgebungZeichnen(QPainter& painter) const
{
    painter.fillRect(QRectF(0, 0, BREITE, HOEHE), FARBE_GRUEN);
    painter.fillRect(QRectF(0, AUSFAHRT_OBEN, BREITE, EINFAHRT_UNTEN - AUSFAHRT_OBEN), FARBE_ASPHALT);

    painter.setPen(Qt::NoPen);
    painter.setBrush(FARBE_INSEL);
    painter.drawRoundedRect(QRectF(INSEL_LINKS, INSEL_OBEN, INSEL_RECHTS - INSEL_LINKS, INSEL_UNTEN - INSEL_OBEN), 30, 30);

    painter.setPen(QPen(QColor(230, 230, 230), 4));
    const double pfeil_y_aus = ausfahrt_.mitte_y;
    const double pfeil_y_ein = einfahrt_.mitte_y;
    painter.drawLine(QPointF(95, pfeil_y_aus), QPointF(35, pfeil_y_aus));
    painter.drawLine(QPointF(35, pfeil_y_aus), QPointF(50, pfeil_y_aus - 10));
    painter.drawLine(QPointF(35, pfeil_y_aus), QPointF(50, pfeil_y_aus + 10));
    painter.drawLine(QPointF(780, pfeil_y_ein), QPointF(830, pfeil_y_ein));
    painter.drawLine(QPointF(830, pfeil_y_ein), QPointF(815, pfeil_y_ein - 10));
    painter.drawLine(QPointF(830, pfeil_y_ein), QPointF(815, pfeil_y_ein + 10));

    QFont schrift = painter.font();
    schrift.setPointSize(9);
    schrift.setBold(true);
    painter.setFont(schrift);
    painter.setPen(QColor(235, 235, 235));
    painter.drawText(QRectF(10, AUSFAHRT_OBEN + 4, 200, 18), Qt::AlignLeft, "AUSFAHRT");
    painter.drawText(QRectF(10, EINFAHRT_UNTEN - 22, 200, 18), Qt::AlignLeft, "EINFAHRT");
}

void ZufahrtWidget::spurZeichnen(QPainter& painter, const Spur& spur) const
{
    const QRectF schleife(spur.halteposition + SCHLEIFE_RAND, spur.mitte_y - AUTO_BREITE / 2,
                          AUTO_LAENGE - 2 * SCHLEIFE_RAND, AUTO_BREITE);
    painter.setPen(QPen(spur.sensor_aktiv ? QColor(241, 196, 15) : QColor(150, 150, 150), 3));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(schleife);

    const QRectF schliessschleife(spur.schliess_x, spur.mitte_y - AUTO_BREITE / 2, SCHLIESSSCHLEIFE_BREITE, AUTO_BREITE);
    painter.setPen(QPen(spur.schliess_aktiv ? QColor(241, 196, 15) : QColor(150, 150, 150), 3));
    painter.drawRect(schliessschleife);

    if (!spur.kennzeichen.isEmpty()) {
        autoZeichnen(painter, spur.auto_x, spur.mitte_y, spur.richtung, spur.kennzeichen);
    } else if (!spur.abfahrendes_kennzeichen.isEmpty()) {
        const int fahrtrichtung = spur.wendet ? -spur.richtung : spur.richtung;
        autoZeichnen(painter, spur.auto_x, spur.mitte_y, fahrtrichtung, spur.abfahrendes_kennzeichen);
    }
}

// Schraegbild: der Baum schwenkt nach oben, sein Schatten auf der Fahrbahn wird kuerzer.
void ZufahrtWidget::schrankeZeichnen(QPainter& painter, const Spur& spur) const
{
    const bool einfahrt = spur.richtung > 0;
    const double pfosten_y = einfahrt ? INSEL_UNTEN - 6 : INSEL_OBEN + 6;
    const double winkel = spur.schranken_winkel * GRAD_ZU_BOGENMASS;
    const double am_boden = SCHRANKEN_LAENGE * std::cos(winkel);
    const double hoehe = SCHRANKEN_LAENGE * std::sin(winkel);
    const double quer = einfahrt ? am_boden : -am_boden;
    const QPointF drehpunkt(spur.schranke_x, pfosten_y);
    const QPointF schatten_ende(spur.schranke_x, pfosten_y + quer);
    const QPointF spitze(spur.schranke_x + HOEHE_X * hoehe, pfosten_y + quer - HOEHE_Y * hoehe);

    painter.setPen(QPen(QColor(0, 0, 0, 70), 7, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(drehpunkt, schatten_ende);
    painter.setPen(QPen(QColor(220, 50, 50), 7, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(drehpunkt, spitze);
    painter.setPen(QPen(Qt::white, 7, Qt::DashLine, Qt::FlatCap));
    painter.drawLine(drehpunkt, spitze);

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(90, 90, 90));
    painter.drawRect(QRectF(spur.schranke_x - 12, pfosten_y - 12, 24, 24));
    ledZeichnen(painter, QPointF(spur.schranke_x, pfosten_y), 5,
                spur.schranke_offen ? QColor(46, 204, 113) : QColor(231, 76, 60));
}

// Gruen = Kennzeichen gelesen, rot = nicht lesbar.
void ZufahrtWidget::kameraZeichnen(QPainter& painter, const Spur& spur, double insel_kante_y) const
{
    const QPointF kamera(spur.kamera_x, insel_kante_y);
    const double front_x = spur.richtung > 0 ? spur.halteposition + AUTO_LAENGE : spur.halteposition;
    const QColor farbe = spur.kennzeichen_lesbar ? QColor(46, 204, 113) : QColor(231, 76, 60);
    if (!spur.kennzeichen.isEmpty()) {
        QPolygonF strahl;
        strahl << kamera << QPointF(front_x, spur.mitte_y - 26) << QPointF(front_x, spur.mitte_y + 26);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(farbe.red(), farbe.green(), farbe.blue(), 90));
        painter.drawPolygon(strahl);
    }
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(40, 40, 40));
    painter.drawEllipse(kamera, 10, 10);
    ledZeichnen(painter, kamera, 4, spur.kennzeichen.isEmpty() ? QColor(110, 110, 110) : farbe);
}

void ZufahrtWidget::ticketautomatZeichnen(QPainter& painter) const
{
    const QRectF gehaeuse(TICKETAUTOMAT_X, INSEL_UNTEN - 46, 54, 40);
    painter.setPen(Qt::NoPen);
    painter.setBrush(FARBE_GERAET);
    painter.drawRoundedRect(gehaeuse, 5, 5);
    textKasten(painter, gehaeuse.adjusted(4, 4, -4, -20), "TICKET", QColor(236, 240, 241), FARBE_GERAET, 6);
    ledZeichnen(painter, QPointF(gehaeuse.center().x(), gehaeuse.bottom() - 11), 4, QColor(46, 134, 222));
    if (ticket_bereit_) {
        painter.setBrush(Qt::white);
        painter.setPen(QPen(Qt::black, 0.5));
        painter.drawRect(QRectF(gehaeuse.center().x() - 10, gehaeuse.bottom() - 2, 20, 14));
    }
}

void ZufahrtWidget::bezahlautomatZeichnen(QPainter& painter) const
{
    const QRectF gehaeuse(BEZAHLAUTOMAT_X, INSEL_OBEN + 6, 60, 44);
    painter.setPen(Qt::NoPen);
    painter.setBrush(FARBE_GERAET);
    painter.drawRoundedRect(gehaeuse, 5, 5);
    painter.setBrush(QColor(15, 40, 30));
    painter.drawRect(QRectF(gehaeuse.left() + 5, gehaeuse.top() + 5, 50, 16));
    ledZeichnen(painter, QPointF(gehaeuse.left() + 14, gehaeuse.bottom() - 10), 5, scanner_led_);
    textKasten(painter, QRectF(gehaeuse.left() + 26, gehaeuse.bottom() - 18, 30, 14), "NFC",
               QColor(236, 240, 241), FARBE_GERAET, 6);

    const QRectF display(530, 4, 290, 52);
    painter.setPen(QPen(QColor(40, 40, 40), 1, Qt::DashLine));
    painter.drawLine(QPointF(gehaeuse.center().x(), gehaeuse.top()), QPointF(display.left() + 20, display.bottom()));
    painter.setPen(QPen(FARBE_GERAET, 3));
    painter.setBrush(QColor(15, 40, 30));
    painter.drawRect(display);
    QFont schrift = painter.font();
    schrift.setPointSize(8);
    schrift.setBold(false);
    painter.setFont(schrift);
    painter.setPen(QColor(120, 255, 170));
    painter.drawText(display.adjusted(6, 3, -6, -3), Qt::AlignLeft | Qt::AlignVCenter | Qt::TextWordWrap,
                     display_text_);
}

void ZufahrtWidget::anzeigetafelZeichnen(QPainter& painter) const
{
    const QRectF tafel(40, EINFAHRT_UNTEN + 22, 150, 48);
    painter.setPen(QPen(QColor(90, 90, 90), 4));
    painter.drawLine(QPointF(tafel.center().x(), tafel.bottom()), QPointF(tafel.center().x(), HOEHE));
    const bool besetzt = anzeige_text_ == "BESETZT";
    textKasten(painter, tafel, anzeige_text_, QColor(20, 20, 20),
               besetzt ? QColor(231, 76, 60) : QColor(46, 204, 113), 16);
}

void ZufahrtWidget::parkhausZeichnen(QPainter& painter) const
{
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(127, 140, 141));
    painter.drawRect(QRectF(PARKHAUS_X, 0, BREITE - PARKHAUS_X, HOEHE));
    painter.setBrush(QColor(52, 58, 64));
    painter.drawRect(QRectF(PARKHAUS_X, AUSFAHRT_OBEN, 26, INSEL_OBEN - AUSFAHRT_OBEN));
    painter.drawRect(QRectF(PARKHAUS_X, INSEL_UNTEN, 26, EINFAHRT_UNTEN - INSEL_UNTEN));

    QFont schrift = painter.font();
    schrift.setPointSize(13);
    schrift.setBold(true);
    painter.setFont(schrift);
    painter.setPen(Qt::white);
    painter.drawText(QRectF(PARKHAUS_X + 26, INSEL_OBEN, BREITE - PARKHAUS_X - 26, INSEL_UNTEN - INSEL_OBEN),
                     Qt::AlignCenter, "PARKHAUS");
}

void ZufahrtWidget::autoZeichnen(QPainter& painter, double x, double mitte_y, int richtung, const QString& kennzeichen)
{
    const QRectF karosserie(x, mitte_y - AUTO_BREITE / 2, AUTO_LAENGE, AUTO_BREITE);
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(41, 128, 185));
    painter.drawRoundedRect(karosserie, 14, 14);

    const double front_x = richtung > 0 ? karosserie.right() : karosserie.left();
    const double scheibe_x = richtung > 0 ? front_x - 52 : front_x + 30;
    painter.setBrush(QColor(200, 225, 245));
    painter.drawRect(QRectF(scheibe_x, mitte_y - AUTO_BREITE / 2 + 7, 22, AUTO_BREITE - 14));

    painter.setBrush(Qt::white);
    painter.setPen(QPen(Qt::black, 1));
    painter.drawRect(QRectF(richtung > 0 ? front_x - 4 : front_x - 2, mitte_y - 18, 6, 36));
    textKasten(painter, QRectF(karosserie.center().x() - 50, mitte_y - 11, 100, 22), kennzeichen,
               Qt::white, Qt::black, 9);
}

void ZufahrtWidget::ledZeichnen(QPainter& painter, const QPointF& mitte, double radius, const QColor& farbe)
{
    painter.setPen(QPen(QColor(30, 30, 30), 1));
    painter.setBrush(farbe);
    painter.drawEllipse(mitte, radius, radius);
}

void ZufahrtWidget::textKasten(QPainter& painter, const QRectF& rechteck, const QString& text,
                               const QColor& hintergrund, const QColor& schrift, int punkt_groesse)
{
    painter.setPen(Qt::NoPen);
    painter.setBrush(hintergrund);
    painter.drawRoundedRect(rechteck, 4, 4);
    QFont font = painter.font();
    font.setPointSize(punkt_groesse);
    font.setBold(true);
    painter.setFont(font);
    painter.setPen(schrift);
    painter.drawText(rechteck, Qt::AlignCenter, text);
}
