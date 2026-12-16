#include "schrankendetailfenster.h"
#include "parkbetrieb.h"
#include "schrankendetailwidget.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace {
const int FENSTER_BREITE = 1080;
const int FENSTER_HOEHE = 660;
}

SchrankenDetailFenster::SchrankenDetailFenster(Parkbetrieb& betrieb)
    : QWidget(),
      betrieb_(betrieb),
      detail_(new SchrankenDetailWidget()),
      schranken_auswahl_(new QComboBox()),
      gehaeuse_button_(new QPushButton("Gehaeuse oeffnen"))
{
    gehaeuse_button_->setCheckable(true);
    schranken_auswahl_->addItem("Einfahrtschranke");
    schranken_auswahl_->addItem("Ausfahrtschranke");

    auto* kopf = new QHBoxLayout();
    kopf->addWidget(new QLabel("Schranke:"));
    kopf->addWidget(schranken_auswahl_);
    kopf->addWidget(gehaeuse_button_);
    kopf->addStretch();
    kopf->addWidget(new QLabel("Folgt live der Schranke im Fenster Ein-/Ausfahrt."));

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(kopf);
    layout->addWidget(detail_, 1);
    setWindowTitle("SmartPark - Schranke im Detail");
    resize(FENSTER_BREITE, FENSTER_HOEHE);

    connect(&betrieb_, &Parkbetrieb::zustandGeaendert, this, &SchrankenDetailFenster::aktualisieren);
    connect(schranken_auswahl_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SchrankenDetailFenster::schrankeGewechselt);
    connect(gehaeuse_button_, &QPushButton::toggled, this, [this](bool offen) {
        detail_->setGehaeuseOffen(offen);
        gehaeuse_button_->setText(offen ? "Gehaeuse schliessen" : "Gehaeuse oeffnen");
    });
    schrankeGewechselt();
}

bool SchrankenDetailFenster::istSchrankeOffen()
{
    Parkhaus& parkhaus = betrieb_.getParkhaus();
    return schranken_auswahl_->currentIndex() == EINFAHRT ? parkhaus.getEinfahrtSchranke().istOffen()
                                                          : parkhaus.getAusfahrtSchranke().istOffen();
}

void SchrankenDetailFenster::schrankeGewechselt()
{
    detail_->stellungUebernehmen(istSchrankeOffen());
    aktualisieren();
}

void SchrankenDetailFenster::aktualisieren()
{
    Parkhaus& parkhaus = betrieb_.getParkhaus();
    const bool einfahrt = schranken_auswahl_->currentIndex() == EINFAHRT;
    const bool schleife = einfahrt ? parkhaus.getEinfahrtSensor().fahrzeugErkennen()
                                         || parkhaus.getEinfahrtSchliessSensor().fahrzeugErkennen()
                                   : parkhaus.getAusfahrtSensor().fahrzeugErkennen()
                                         || parkhaus.getAusfahrtSchliessSensor().fahrzeugErkennen();
    detail_->zustandSetzen(istSchrankeOffen(), schleife);
}
