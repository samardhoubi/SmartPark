#ifndef GRUNDRISSWIDGET_H
#define GRUNDRISSWIDGET_H

#include "RoutenPlanung.h"

#include <QTimer>
#include <QWidget>

#include <vector>

class Parkhaus;

// Zeichnet eine Ebene des Parkhauses mit Stellplaetzen, LEDs, Fahrzeugen und Route.
class GrundrissWidget : public QWidget
{
    Q_OBJECT

public:
    static constexpr int KEIN_STELLPLATZ = 0;

    explicit GrundrissWidget(Parkhaus& parkhaus);

    int getEbene() const { return ebene_; }
    void ebeneSetzen(int ebene);
    void routeSetzen(const std::vector<RoutenPlanung::Feld>& pfad);
    void routeLoeschen();
    void auswahlSetzen(int stellplatz);
    static int ebeneVon(int stellplatz);

    QSize sizeHint() const override;
    static QWidget* legendeErstellen();

signals:
    void stellplatzAngeklickt(int stellplatz);
    void ebeneGewechselt(int ebene);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private slots:
    void blinken();

private:
    Parkhaus& parkhaus_;
    std::vector<RoutenPlanung::Feld> pfad_;
    int ebene_;
    int ausgewaehlt_;
    bool blink_an_;
    QTimer blink_timer_;

    static QSize grundrissGroesse();
    double feldGroesse() const;
    int stellplatzNummer(int zeile, int spalte) const;
    void feldZeichnen(QPainter& painter, const QRectF& rechteck, char zeichen) const;
    void stellplatzZeichnen(QPainter& painter, const QRectF& rechteck, int stellplatz) const;
    void fahrzeugZeichnen(QPainter& painter, const QRectF& rechteck, const QString& kennzeichen) const;
    void routeZeichnen(QPainter& painter, double feld_groesse) const;
};

#endif // GRUNDRISSWIDGET_H
