#ifndef ZUGTICKET_GIBMALNENZUG_H
#define ZUGTICKET_GIBMALNENZUG_H

#include <QListWidgetItem>
#include <QDialog>
#include "../backend/trainticket.h"

namespace Ui {
class Zugticket_gibmalnenzug;
}

class Zugticket_gibmalnenzug : public QDialog
{
    Q_OBJECT

public:
    explicit Zugticket_gibmalnenzug(QWidget *parent, TrainTicket* trainticket);
    ~Zugticket_gibmalnenzug();
    std::string tickettype(std::string ticket);
private slots:
    void on_Preiszug_valueChanged(double arg1);


    void on_biszug_dateTimeChanged(const QDateTime &dateTime);

    void on_vonzug_dateTimeChanged(const QDateTime &dateTime);

    void on_abfahrt_textChanged(const QString &arg1);

    void on_ankunft_textChanged(const QString &arg1);

    void on_tickettype_textChanged(const QString &arg1);

    void on_zwstationen_itemChanged(QListWidgetItem *item);

private:
    TrainTicket* trainticket;
    Ui::Zugticket_gibmalnenzug *ui;
};

#endif // ZUGTICKET_GIBMALNENZUG_H
