#ifndef ZUGTICKET_GIBMALNENZUG_H
#define ZUGTICKET_GIBMALNENZUG_H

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

private:
    TrainTicket* trainticket;
    Ui::Zugticket_gibmalnenzug *ui;
};

#endif // ZUGTICKET_GIBMALNENZUG_H
