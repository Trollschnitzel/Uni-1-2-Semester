#ifndef FLUGBUCHUNG_H
#define FLUGBUCHUNG_H

#include <QDialog>
#include "../backend/flightbooking.h"

namespace Ui {
class Flugbuchung;
}

class Flugbuchung : public QDialog
{
    Q_OBJECT

public:
    explicit Flugbuchung(QWidget *parent, FlightBooking* flightbooking);
    ~Flugbuchung();

private:
    Ui::Flugbuchung *ui;
    FlightBooking* flightbooking;
};

#endif // FLUGBUCHUNG_H
