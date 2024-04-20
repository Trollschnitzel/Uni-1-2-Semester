#include "myqtablewidgetitem.h"

MyQTableWidgetItem::MyQTableWidgetItem(Booking* booking, const QString& text)
    : QTableWidgetItem(text), booking(booking)
{

}

MyQTableWidgetItem::MyQTableWidgetItem(Booking *booking, const QIcon &icon, const QString &text)
    : QTableWidgetItem(icon, text), booking(booking)
{

}
