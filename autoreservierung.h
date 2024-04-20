#ifndef AUTORESERVIERUNG_H
#define AUTORESERVIERUNG_H

#include <QDialog>
#include "../backend/rentalcarreservation.h"

namespace Ui {
class Autoreservierung;
}

class Autoreservierung : public QDialog
{
    Q_OBJECT

public:
    explicit Autoreservierung(QWidget *parent, RentalCarReservation* carbooking);
    ~Autoreservierung();

private:
    Ui::Autoreservierung *ui;
    RentalCarReservation* carbooking;
};

#endif // AUTORESERVIERUNG_H
