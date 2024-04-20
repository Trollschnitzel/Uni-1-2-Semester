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
    std::string get_buchungsklasse(std::string klasse);


private slots:
    void on_Preisflug_valueChanged(double arg1);

    void on_Bisflug_dateChanged(const QDate &date);

    void on_Airline_textChanged(const QString &arg1);

    void on_Startort_textChanged(const QString &arg1);

    void on_Landeort_textChanged(const QString &arg1);

    void on_Buchungsklasse_textChanged(const QString &arg1);

    void on_Vonflug_dateChanged(const QDate &date);

private:
    Ui::Flugbuchung *ui;
    FlightBooking* flightbooking;
};

#endif // FLUGBUCHUNG_H
