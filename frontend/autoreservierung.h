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

private slots:
    void on_Preisbox_valueChanged(double arg1);



    void on_Bis_dateChanged(const QDate &date);

    void on_Abholen_textChanged(const QString &arg1);

    void on_Abgeben_textChanged(const QString &arg1);

    void on_Firma_textChanged(const QString &arg1);

    void on_Von_dateChanged(const QDate &date);

private:
    Ui::Autoreservierung *ui;
    RentalCarReservation* carbooking;
};

#endif // AUTORESERVIERUNG_H
