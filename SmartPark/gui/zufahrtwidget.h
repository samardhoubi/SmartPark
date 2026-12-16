#ifndef ZUFAHRTWIDGET_H
#define ZUFAHRTWIDGET_H

#include <QColor>
#include <QString>
#include <QTimer>
#include <QWidget>

class QPainter;

// Draufsicht auf Ein- und Ausfahrt mit Schleifen, Kameras, Automaten und Schranken.
class ZufahrtWidget : public QWidget
{
    Q_OBJECT

public:
    ZufahrtWidget();

    void einfahrtSetzen(const QString& kennzeichen, bool schranke_offen, bool sensor_aktiv, bool schliess_aktiv,
                        bool kennzeichen_lesbar, bool ticket_bereit);
    void ausfahrtSetzen(const QString& kennzeichen, bool schranke_offen, bool sensor_aktiv, bool schliess_aktiv,
                        bool kennzeichen_lesbar, const QString& display_text, const QColor& scanner_led);
    void anzeigetafelSetzen(const QString& text);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private slots:
    void animationsSchritt();

private:
    struct Spur {
        int richtung;
        double mitte_y;
        double halteposition;
        double start_x;
        double schranke_x;
        double kamera_x;
        double schliess_x;
        QString kennzeichen;
        QString abfahrendes_kennzeichen;
        bool wendet;
        double auto_x;
        double schranken_winkel;
        bool schranke_offen;
        bool sensor_aktiv;
        bool schliess_aktiv;
        bool kennzeichen_lesbar;
    };

    Spur einfahrt_;
    Spur ausfahrt_;
    bool ticket_bereit_;
    QString display_text_;
    QColor scanner_led_;
    QString anzeige_text_;
    QTimer animation_timer_;

    static void spurSetzen(Spur& spur, const QString& kennzeichen, bool schranke_offen, bool sensor_aktiv,
                           bool schliess_aktiv, bool kennzeichen_lesbar);
    static void spurBewegen(Spur& spur);

    void umgebungZeichnen(QPainter& painter) const;
    void spurZeichnen(QPainter& painter, const Spur& spur) const;
    void schrankeZeichnen(QPainter& painter, const Spur& spur) const;
    void kameraZeichnen(QPainter& painter, const Spur& spur, double insel_kante_y) const;
    void ticketautomatZeichnen(QPainter& painter) const;
    void bezahlautomatZeichnen(QPainter& painter) const;
    void anzeigetafelZeichnen(QPainter& painter) const;
    void parkhausZeichnen(QPainter& painter) const;
    static void autoZeichnen(QPainter& painter, double x, double mitte_y, int richtung, const QString& kennzeichen);
    static void ledZeichnen(QPainter& painter, const QPointF& mitte, double radius, const QColor& farbe);
    static void textKasten(QPainter& painter, const QRectF& rechteck, const QString& text,
                           const QColor& hintergrund, const QColor& schrift, int punkt_groesse);
};

#endif // ZUFAHRTWIDGET_H
