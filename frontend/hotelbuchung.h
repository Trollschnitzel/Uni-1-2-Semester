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
    std::string roomtype(std::string type);

private slots:
    void on_Preishotel_valueChanged(double arg1);

    void on_Bishotel_dateChanged(const QDate &date);

    void on_Hotel_textChanged(const QString &arg1);

    void on_Stadt_textChanged(const QString &arg1);

    void on_roomtype_textChanged(const QString &arg1);

    void on_Vonhotel_dateChanged(const QDate &date);

private:
    Ui::Hotelbuchung *ui;
    HotelBooking* hotelbooking;

};

#endif // HOTELBUCHUNG_H
