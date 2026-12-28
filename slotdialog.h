#ifndef SLOTDIALOG_H
#define SLOTDIALOG_H

#include <QDialog>
#include <QString>

class SlotDialog : public QDialog
{
    Q_OBJECT

public:
    struct Details {
        QString vehicleModel;
        double weightG = 0;
        QString barcode;
        QString qualification;
        double weightDifferenceG = 0;
        QString serialNumber;
        QString orderNumber;
    };

    explicit SlotDialog(const Details &details, QWidget *parent = nullptr);

    bool addToNgRequested() const { return m_addToNgRequested; }

private slots:
    void onAddToNgClicked();

private:
    bool m_addToNgRequested = false;
};

#endif // SLOTDIALOG_H
