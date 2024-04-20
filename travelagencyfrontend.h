#ifndef TRAVELAGENCYFRONTEND_H
#define TRAVELAGENCYFRONTEND_H
#include "../backend/travelagency.h"
#include <QMainWindow>
#include <QListWidgetItem>

QT_BEGIN_NAMESPACE
namespace Ui { class TravelAgencyFrontend; }
QT_END_NAMESPACE

class TravelAgencyFrontend : public QMainWindow
{
    Q_OBJECT

public:
    TravelAgencyFrontend(TravelAgency *TravelAgencyPointer, QWidget *parent = nullptr);
    ~TravelAgencyFrontend();

private slots:
    void on_actionEinlesen_Ctrl_I_triggered();

    void on_BuchungsListe_itemDoubleClicked(QListWidgetItem *item);

private:
    void readfromfile(std::string nameofFile);
    Ui::TravelAgencyFrontend *ui;
    TravelAgency *TravelAgencyPointer;
};
#endif // TRAVELAGENCYFRONTEND_H
