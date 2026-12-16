#include "schrankendetailwidget.h"

#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QPolygonF>

#include <algorithm>
#include <cmath>

namespace {
const double BREITE = 1000.0;
const double HOEHE = 600.0;
const double BODEN_Y = 540.0;
const double PI = 3.14159265358979;

const int ANIMATION_MS = 30;
const double WINKEL_SCHRITT = 3.0;
const double WINKEL_OFFEN = 90.0;

const QRectF GEHAEUSE(120, 280, 220, 260);
const double DECKEL_HOEHE = 22.0;
const QPointF WELLE(312, 318);
const double BAUM_LAENGE = 300.0;
const double BAUM_HOEHE = 22.0;

const double HEBEL_LAENGE = 58.0;
const QPointF GETRIEBE_WELLE(206, 462);
const double KURBEL_RADIUS = 40.0;
const double SCHUBSTANGE = 132.0;
const QPointF FEDER_ANKER(300, 525);
const QRectF MOTOR(132, 440, 48, 44);
const QRectF GETRIEBE(180, 432, 62, 60);
const QRectF PLATINE(134, 314, 92, 62);

const QColor GEHAEUSE_GELB(245, 182, 25);
const QColor GEHAEUSE_DUNKEL(196, 140, 10);
const QColor DECKEL(70, 74, 80);
const QColor INNEN(54, 58, 64);
const QColor METALL(176, 184, 190);
const QColor METALL_DUNKEL(110, 118, 125);
const QColor ROT(214, 48, 49);
const QColor LED_AN(255, 60, 60);
const QColor GRUEN(46, 204, 113);

double bogen(double grad)
{
    return grad * PI / 180.0;
}

double abstand(const QPointF& a, const QPointF& b)
{
    return std::hypot(b.x() - a.x(), b.y() - a.y());
}
}

SchrankenDetailWidget::SchrankenDetailWidget()
    : QWidget(),
      befehl_offen_(false),
      schleife_belegt_(false),
      gehaeuse_offen_(false),
      winkel_(0.0),
      phase_(0.0),
      animation_timer_()
{
    setMinimumSize(static_cast<int>(BREITE * 0.6), static_cast<int>(HOEHE * 0.6));
    connect(&animation_timer_, &QTimer::timeout, this, &SchrankenDetailWidget::animationsSchritt);
    animation_timer_.start(ANIMATION_MS);
}

QSize SchrankenDetailWidget::sizeHint() const
{
    return QSize(static_cast<int>(BREITE), static_cast<int>(HOEHE));
}

void SchrankenDetailWidget::zustandSetzen(bool befehl_offen, bool schleife_belegt)
{
    befehl_offen_ = befehl_offen;
    schleife_belegt_ = schleife_belegt;
    update();
}

void SchrankenDetailWidget::stellungUebernehmen(bool offen)
{
    winkel_ = offen ? WINKEL_OFFEN : 0.0;
    update();
}

void SchrankenDetailWidget::setGehaeuseOffen(bool offen)
{
    gehaeuse_offen_ = offen;
    update();
}

void SchrankenDetailWidget::animationsSchritt()
{
    if (befehl_offen_ && !endschalterOben()) {
        winkel_ = std::min(winkel_ + WINKEL_SCHRITT, WINKEL_OFFEN);
    } else if (!befehl_offen_ && !endschalterUnten()) {
        winkel_ = std::max(winkel_ - WINKEL_SCHRITT, 0.0);
    }
    phase_ += 1.0;
    update();
}

bool SchrankenDetailWidget::motorLaeuft() const
{
    return befehl_offen_ ? !endschalterOben() : !endschalterUnten();
}

bool SchrankenDetailWidget::endschalterOben() const
{
    return winkel_ >= WINKEL_OFFEN;
}

bool SchrankenDetailWidget::endschalterUnten() const
{
    return winkel_ <= 0.0;
}

// Der Hebel sitzt fest auf der Welle und zeigt dem Baum gegenueber ins Gehaeuse.
QPointF SchrankenDetailWidget::hebelEnde() const
{
    return WELLE + QPointF(-HEBEL_LAENGE * std::cos(bogen(winkel_)), HEBEL_LAENGE * std::sin(bogen(winkel_)));
}

// Kurbelzapfen = Schnittpunkt von Kurbelkreis und Kreis um das Hebelende (Schubstange).
QPointF SchrankenDetailWidget::kurbelZapfen() const
{
    const QPointF hebel = hebelEnde();
    const double d = abstand(GETRIEBE_WELLE, hebel);
    const double a = (KURBEL_RADIUS * KURBEL_RADIUS - SCHUBSTANGE * SCHUBSTANGE + d * d) / (2 * d);
    const double h = std::sqrt(std::max(0.0, KURBEL_RADIUS * KURBEL_RADIUS - a * a));
    const QPointF richtung = (hebel - GETRIEBE_WELLE) / d;
    const QPointF basis = GETRIEBE_WELLE + richtung * a;
    return basis + QPointF(richtung.y(), -richtung.x()) * h;
}

QString SchrankenDetailWidget::zustandText() const
{
    if (motorLaeuft()) {
        return befehl_offen_ ? "OEFFNET" : "SCHLIESST";
    }
    return befehl_offen_ ? "OFFEN" : "ZU";
}

void SchrankenDetailWidget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor(30, 33, 38));
    const double massstab = std::min(width() / BREITE, height() / HOEHE);
    painter.translate((width() - BREITE * massstab) / 2, (height() - HOEHE * massstab) / 2);
    painter.scale(massstab, massstab);
    painter.setClipRect(QRectF(0, 0, BREITE, HOEHE));

    umgebungZeichnen(painter);
    baumZeichnen(painter);
    if (gehaeuse_offen_) {
        gehaeuseInnenZeichnen(painter);
    } else {
        gehaeuseAussenZeichnen(painter);
    }
    ampelZeichnen(painter);
    statusZeichnen(painter);
}

void SchrankenDetailWidget::umgebungZeichnen(QPainter& painter) const
{
    QLinearGradient himmel(0, 0, 0, BODEN_Y);
    himmel.setColorAt(0.0, QColor(150, 196, 235));
    himmel.setColorAt(1.0, QColor(222, 236, 246));
    painter.fillRect(QRectF(0, 0, BREITE, BODEN_Y), himmel);

    painter.fillRect(QRectF(560, 170, 440, BODEN_Y - 170), QColor(180, 186, 190));
    painter.setPen(QPen(QColor(150, 156, 160), 2));
    for (double y = 230; y < BODEN_Y; y += 60) {
        painter.drawLine(QPointF(560, y), QPointF(BREITE, y));
    }

    painter.fillRect(QRectF(0, BODEN_Y, BREITE, HOEHE - BODEN_Y), QColor(72, 76, 82));
    painter.fillRect(QRectF(0, BODEN_Y, BREITE, 6), QColor(150, 150, 150));
    painter.fillRect(QRectF(GEHAEUSE.left() - 18, BODEN_Y - 6, GEHAEUSE.width() + 36, 12), QColor(160, 160, 155));

    painter.setPen(QPen(schleife_belegt_ ? QColor(241, 196, 15) : QColor(120, 120, 120), 4));
    painter.drawLine(QPointF(400, BODEN_Y + 26), QPointF(600, BODEN_Y + 26));
    QFont schrift = painter.font();
    schrift.setPointSize(9);
    schrift.setBold(true);
    painter.setFont(schrift);
    painter.setPen(schleife_belegt_ ? QColor(241, 196, 15) : QColor(190, 190, 190));
    painter.drawText(QRectF(340, BODEN_Y + 32, 320, 20), Qt::AlignCenter,
                     schleife_belegt_ ? "Induktionsschleife: Fahrzeug erkannt" : "Induktionsschleife");
}

void SchrankenDetailWidget::baumZeichnen(QPainter& painter) const
{
    painter.save();
    painter.translate(WELLE);
    painter.rotate(-winkel_);
    const QRectF profil(-16, -BAUM_HOEHE / 2, BAUM_LAENGE + 16, BAUM_HOEHE);
    painter.setPen(QPen(QColor(160, 160, 160), 1));
    painter.setBrush(QColor(248, 248, 248));
    painter.drawRoundedRect(profil, 6, 6);

    painter.setPen(Qt::NoPen);
    painter.setBrush(ROT);
    for (double x = 40; x < BAUM_LAENGE - 20; x += 70) {
        painter.drawRect(QRectF(x, -BAUM_HOEHE / 2 + 1, 35, BAUM_HOEHE - 2));
    }
    painter.setBrush(QColor(30, 30, 30));
    painter.drawRect(QRectF(0, BAUM_HOEHE / 2 - 3, BAUM_LAENGE, 4));

    const bool blink_an = static_cast<int>(phase_ / 8) % 2 == 0;
    const bool leds = motorLaeuft() ? blink_an : endschalterUnten();
    painter.setBrush(leds ? LED_AN : QColor(120, 40, 40));
    for (double x = 30; x < BAUM_LAENGE; x += 45) {
        painter.drawEllipse(QPointF(x, 0), 3.2, 3.2);
    }
    painter.restore();
}

void SchrankenDetailWidget::gehaeuseAussenZeichnen(QPainter& painter) const
{
    QLinearGradient lack(GEHAEUSE.left(), 0, GEHAEUSE.right(), 0);
    lack.setColorAt(0.0, GEHAEUSE_DUNKEL);
    lack.setColorAt(0.35, GEHAEUSE_GELB);
    lack.setColorAt(1.0, GEHAEUSE_DUNKEL);
    painter.setPen(QPen(GEHAEUSE_DUNKEL.darker(130), 1.5));
    painter.setBrush(lack);
    painter.drawRoundedRect(GEHAEUSE, 8, 8);
    painter.setBrush(DECKEL);
    painter.drawRoundedRect(QRectF(GEHAEUSE.left() - 6, GEHAEUSE.top() - 6, GEHAEUSE.width() + 12, DECKEL_HOEHE), 6, 6);

    const QRectF tuer(GEHAEUSE.left() + 22, GEHAEUSE.top() + 60, 130, 170);
    painter.setPen(QPen(GEHAEUSE_DUNKEL.darker(140), 1.5));
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(tuer, 4, 4);
    painter.setBrush(QColor(60, 60, 60));
    painter.drawEllipse(QPointF(tuer.right() - 14, tuer.center().y()), 5, 5);
    for (double y = tuer.top() + 18; y < tuer.top() + 60; y += 9) {
        painter.drawLine(QPointF(tuer.left() + 20, y), QPointF(tuer.right() - 34, y));
    }
    QFont schrift = painter.font();
    schrift.setPointSize(10);
    schrift.setBold(true);
    painter.setFont(schrift);
    painter.setPen(QColor(40, 40, 40));
    painter.drawText(QRectF(tuer.left(), tuer.bottom() - 40, tuer.width(), 24), Qt::AlignCenter, "SmartPark");

    painter.setPen(QPen(QColor(20, 20, 20), 1));
    painter.setBrush(QColor(45, 45, 45));
    painter.drawEllipse(WELLE, 18, 18);
    painter.setBrush(METALL);
    for (int schraube = 0; schraube < 4; ++schraube) {
        const double w = bogen(winkel_ + 45 + schraube * 90.0);
        painter.drawEllipse(WELLE + QPointF(11 * std::cos(w), -11 * std::sin(w)), 2.5, 2.5);
    }
}

void SchrankenDetailWidget::gehaeuseInnenZeichnen(QPainter& painter) const
{
    QPolygonF tuer;
    tuer << QPointF(GEHAEUSE.left(), GEHAEUSE.top() + 20) << QPointF(GEHAEUSE.left() - 70, GEHAEUSE.top() + 50)
         << QPointF(GEHAEUSE.left() - 70, GEHAEUSE.bottom() - 10) << QPointF(GEHAEUSE.left(), GEHAEUSE.bottom() - 2);
    painter.setPen(QPen(GEHAEUSE_DUNKEL.darker(140), 1.5));
    painter.setBrush(GEHAEUSE_DUNKEL);
    painter.drawPolygon(tuer);

    painter.setPen(QPen(GEHAEUSE_GELB, 8));
    painter.setBrush(INNEN);
    painter.drawRect(GEHAEUSE.adjusted(4, 4, -4, -4));
    painter.setPen(Qt::NoPen);
    painter.setBrush(DECKEL);
    painter.drawRoundedRect(QRectF(GEHAEUSE.left() - 6, GEHAEUSE.top() - 6, GEHAEUSE.width() + 12, DECKEL_HOEHE), 6, 6);

    steuerungZeichnen(painter);
    federZeichnen(painter);
    motorZeichnen(painter);
    kurbeltriebZeichnen(painter);
    endschalterZeichnen(painter);
}

void SchrankenDetailWidget::motorZeichnen(QPainter& painter) const
{
    QLinearGradient zylinder(0, MOTOR.top(), 0, MOTOR.bottom());
    zylinder.setColorAt(0.0, METALL_DUNKEL);
    zylinder.setColorAt(0.5, METALL);
    zylinder.setColorAt(1.0, METALL_DUNKEL);
    painter.setPen(QPen(QColor(60, 60, 60), 1));
    painter.setBrush(zylinder);
    painter.drawRoundedRect(MOTOR, 6, 6);
    painter.setPen(QPen(METALL_DUNKEL.darker(130), 1));
    for (double x = MOTOR.left() + 6; x < MOTOR.right() - 4; x += 6) {
        painter.drawLine(QPointF(x, MOTOR.top() + 3), QPointF(x, MOTOR.bottom() - 3));
    }
    painter.setPen(QPen(QColor(60, 60, 60), 1));
    painter.setBrush(QColor(90, 96, 104));
    painter.drawRoundedRect(GETRIEBE, 5, 5);

    painter.setPen(QPen(QColor(30, 30, 30), 3));
    painter.setBrush(Qt::NoBrush);
    QPainterPath kabel(QPointF(PLATINE.left() + 16, PLATINE.bottom()));
    kabel.cubicTo(QPointF(PLATINE.left() + 10, 410), QPointF(MOTOR.left() + 6, 410), QPointF(MOTOR.left() + 10, MOTOR.top()));
    painter.drawPath(kabel);
    painter.setPen(QPen(motorLaeuft() ? GRUEN : QColor(80, 80, 80), 2));
    painter.drawPath(kabel);
}

void SchrankenDetailWidget::kurbeltriebZeichnen(QPainter& painter) const
{
    const QPointF zapfen = kurbelZapfen();
    const QPointF hebel = hebelEnde();

    painter.setPen(QPen(QColor(40, 40, 40), 1));
    painter.setBrush(METALL);
    painter.drawEllipse(GETRIEBE_WELLE, 12, 12);
    painter.setPen(QPen(METALL_DUNKEL, 12, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(GETRIEBE_WELLE, zapfen);

    painter.setPen(QPen(QColor(200, 205, 210), 9, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(zapfen, hebel);
    painter.setPen(QPen(QColor(90, 90, 90), 1));
    painter.setBrush(QColor(40, 40, 40));
    painter.drawEllipse(GETRIEBE_WELLE, 6, 6);
    painter.drawEllipse(zapfen, 5, 5);

    painter.setPen(QPen(METALL_DUNKEL, 14, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(WELLE, hebel);
    painter.setPen(QPen(QColor(90, 90, 90), 1));
    painter.setBrush(QColor(40, 40, 40));
    painter.drawEllipse(hebel, 5, 5);
    painter.setBrush(QColor(45, 45, 45));
    painter.drawEllipse(WELLE, 14, 14);
    painter.setBrush(METALL);
    painter.drawEllipse(WELLE, 5, 5);
}

void SchrankenDetailWidget::federZeichnen(QPainter& painter) const
{
    const QPointF oben = hebelEnde();
    const QPointF richtung = (oben - FEDER_ANKER) / abstand(FEDER_ANKER, oben);
    const QPointF quer(-richtung.y(), richtung.x());
    const int windungen = 16;
    QPainterPath feder(FEDER_ANKER);
    for (int windung = 1; windung < windungen; ++windung) {
        const QPointF punkt = FEDER_ANKER + (oben - FEDER_ANKER) * (static_cast<double>(windung) / windungen);
        feder.lineTo(punkt + quer * (windung % 2 == 0 ? 8.0 : -8.0));
    }
    feder.lineTo(oben);
    painter.setPen(QPen(QColor(220, 220, 225), 2.5));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(feder);
    painter.setPen(Qt::NoPen);
    painter.setBrush(METALL_DUNKEL);
    painter.drawRect(QRectF(FEDER_ANKER.x() - 10, FEDER_ANKER.y(), 20, 8));
}

void SchrankenDetailWidget::endschalterZeichnen(QPainter& painter) const
{
    const QPointF unten_ort = WELLE + QPointF(-HEBEL_LAENGE - 4, -16);
    const QPointF oben_ort = WELLE + QPointF(16, HEBEL_LAENGE + 4);
    for (const auto& [ort, betaetigt] : {std::pair<QPointF, bool>{unten_ort, endschalterUnten()},
                                         std::pair<QPointF, bool>{oben_ort, endschalterOben()}}) {
        painter.setPen(QPen(QColor(20, 20, 20), 1));
        painter.setBrush(QColor(30, 30, 30));
        painter.drawRect(QRectF(ort.x() - 8, ort.y() - 6, 16, 12));
        painter.setBrush(betaetigt ? GRUEN : QColor(90, 90, 90));
        painter.drawEllipse(ort, 3.5, 3.5);
    }
}

void SchrankenDetailWidget::steuerungZeichnen(QPainter& painter) const
{
    painter.setPen(QPen(QColor(10, 60, 30), 1));
    painter.setBrush(QColor(28, 110, 60));
    painter.drawRect(PLATINE);
    painter.setBrush(QColor(20, 20, 20));
    painter.drawRect(QRectF(PLATINE.left() + 10, PLATINE.top() + 10, 30, 20));
    painter.drawRect(QRectF(PLATINE.left() + 50, PLATINE.top() + 8, 12, 24));
    painter.drawRect(QRectF(PLATINE.left() + 66, PLATINE.top() + 8, 12, 24));
    const QColor leds[] = {befehl_offen_ ? QColor(241, 196, 15) : QColor(70, 70, 70),
                           schleife_belegt_ ? QColor(241, 196, 15) : QColor(70, 70, 70),
                           motorLaeuft() ? GRUEN : QColor(70, 70, 70)};
    for (int led = 0; led < 3; ++led) {
        painter.setBrush(leds[led]);
        painter.drawEllipse(QPointF(PLATINE.left() + 16 + led * 14, PLATINE.bottom() - 14), 4, 4);
    }
}

void SchrankenDetailWidget::ampelZeichnen(QPainter& painter) const
{
    const QRectF koerper(GEHAEUSE.left() + 30, GEHAEUSE.top() - 62, 30, 56);
    painter.setPen(QPen(QColor(20, 20, 20), 1));
    painter.setBrush(QColor(35, 35, 35));
    painter.drawRoundedRect(koerper, 6, 6);
    const bool gruen = endschalterOben() && befehl_offen_;
    painter.setBrush(gruen ? QColor(70, 30, 30) : LED_AN);
    painter.drawEllipse(QPointF(koerper.center().x(), koerper.top() + 15), 9, 9);
    painter.setBrush(gruen ? GRUEN : QColor(25, 70, 45));
    painter.drawEllipse(QPointF(koerper.center().x(), koerper.bottom() - 15), 9, 9);
}

void SchrankenDetailWidget::statusZeichnen(QPainter& painter) const
{
    const QRectF chip(20, 16, 210, 34);
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(30, 33, 38, 220));
    painter.drawRoundedRect(chip, 17, 17);
    QFont schrift = painter.font();
    schrift.setPointSize(11);
    schrift.setBold(true);
    painter.setFont(schrift);
    painter.setPen(motorLaeuft() ? QColor(241, 196, 15) : Qt::white);
    painter.drawText(chip, Qt::AlignCenter, "Schranke: " + zustandText());
}
