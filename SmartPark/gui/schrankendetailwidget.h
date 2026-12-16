#ifndef SCHRANKENDETAILWIDGET_H
#define SCHRANKENDETAILWIDGET_H

#include <QPointF>
#include <QString>
#include <QTimer>
#include <QWidget>

class QPainter;

// Realistische Seitenansicht einer Schranke, wahlweise mit offenem Gehaeuse.
class SchrankenDetailWidget : public QWidget
{
    Q_OBJECT

public:
    SchrankenDetailWidget();

    void zustandSetzen(bool befehl_offen, bool schleife_belegt);
    void stellungUebernehmen(bool offen);
    void setGehaeuseOffen(bool offen);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private slots:
    void animationsSchritt();

private:
    bool befehl_offen_;
    bool schleife_belegt_;
    bool gehaeuse_offen_;
    double winkel_;
    double phase_;
    QTimer animation_timer_;

    bool motorLaeuft() const;
    bool endschalterOben() const;
    bool endschalterUnten() const;
    QPointF hebelEnde() const;
    QPointF kurbelZapfen() const;
    QString zustandText() const;

    void umgebungZeichnen(QPainter& painter) const;
    void baumZeichnen(QPainter& painter) const;
    void gehaeuseAussenZeichnen(QPainter& painter) const;
    void gehaeuseInnenZeichnen(QPainter& painter) const;
    void motorZeichnen(QPainter& painter) const;
    void kurbeltriebZeichnen(QPainter& painter) const;
    void federZeichnen(QPainter& painter) const;
    void endschalterZeichnen(QPainter& painter) const;
    void steuerungZeichnen(QPainter& painter) const;
    void ampelZeichnen(QPainter& painter) const;
    void statusZeichnen(QPainter& painter) const;
};

#endif // SCHRANKENDETAILWIDGET_H
