#ifndef SCHRANKENDETAILFENSTER_H
#define SCHRANKENDETAILFENSTER_H

#include <QWidget>

class Parkbetrieb;
class QComboBox;
class QPushButton;
class SchrankenDetailWidget;

// Fenster mit der Detailansicht der Einfahrt- oder Ausfahrtschranke.
class SchrankenDetailFenster : public QWidget
{
    Q_OBJECT

public:
    explicit SchrankenDetailFenster(Parkbetrieb& betrieb);

private slots:
    void aktualisieren();
    void schrankeGewechselt();

private:
    enum Auswahl { EINFAHRT, AUSFAHRT };

    Parkbetrieb& betrieb_;
    SchrankenDetailWidget* detail_;
    QComboBox* schranken_auswahl_;
    QPushButton* gehaeuse_button_;

    bool istSchrankeOffen();
};

#endif // SCHRANKENDETAILFENSTER_H
