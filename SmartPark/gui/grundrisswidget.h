#ifndef GRUNDRISSWIDGET_H
#define GRUNDRISSWIDGET_H

#include "RoutenPlanung.h"

#include <QWidget>

#include <set>
#include <vector>

class GrundrissWidget : public QWidget
{
    Q_OBJECT

public:
    GrundrissWidget();

    void routeSetzen(const std::vector<RoutenPlanung::Feld>& pfad, int ziel_stellplatz);
    void belegungSetzen(int stellplatz, bool belegt);
    void ebeneSetzen(int ebene);

    QSize sizeHint() const override;

    static QWidget* legendeErstellen();

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    std::vector<RoutenPlanung::Feld> pfad_;
    int ziel_stellplatz_;
    int ebene_;
    std::set<int> belegte_stellplaetze_;

    static QSize grundrissGroesse();
    void feldZeichnen(QPainter& painter, const QRectF& rechteck, char zeichen, int stellplatz) const;
    void beschriftungZeichnen(QPainter& painter, const QRectF& rechteck, char zeichen, int stellplatz) const;
    void routeZeichnen(QPainter& painter, double feld_groesse) const;
};

#endif // GRUNDRISSWIDGET_H