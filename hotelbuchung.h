#ifndef HOTELBUCHUNG_H
#define HOTELBUCHUNG_H

#include <QDialog>
#include "../backend/hotelbooking.h"

namespace Ui {
class Hotelbuchung;
}

class Hotelbuchung : public QDialog
{
    Q_OBJECT

public:
    explicit Hotelbuchung(QWidget *parent, HotelBooking* hotelbooking);
    ~Hotelbuchung();

private:
    Ui::Hotelbuchung *ui;
    HotelBooking* hotelbooking;

};

#endif // HOTELBUCHUNG_H
