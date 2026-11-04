#ifndef PARKPLATZ_H
#define PARKPLATZ_H

#include <QObject>

class Parkplatz : public QObject
{
    Q_OBJECT
public:
    explicit Parkplatz(QObject *parent = nullptr);

signals:
};

#endif // PARKPLATZ_H
