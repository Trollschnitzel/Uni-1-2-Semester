#ifndef MYQTABLEWIDGETITEM_H
#define MYQTABLEWIDGETITEM_H

#include <QTableWidgetItem>

class Booking;

class MyQTableWidgetItem : public QTableWidgetItem
{
public:
    MyQTableWidgetItem(Booking* booking, const QString& text);
    MyQTableWidgetItem(Booking* booking, const QIcon& icon, const QString& text);

    Booking* getBooking() const {return booking;}
private:
    Booking* booking;
};

#endif // MYQTABLEWIDGETITEM_H
