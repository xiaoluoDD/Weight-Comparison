#include "slotdialog.h"
#include <QFormLayout>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QLabel>

SlotDialog::SlotDialog(const Details &details, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("槽位详情"));
    setMinimumWidth(320);

    QFormLayout *layout = new QFormLayout(this);
    layout->setHorizontalSpacing(18);
    layout->setVerticalSpacing(10);

    auto addField = [layout](const QString &name, const QString &text) {
        auto *value = new QLabel;
        value->setTextFormat(Qt::PlainText);
        value->setText(text.isEmpty() ? QStringLiteral("-") : text);
        value->setTextInteractionFlags(Qt::TextSelectableByMouse);
        layout->addRow(name, value);
    };
    addField(QStringLiteral("车型:"), details.vehicleModel);
    addField(QStringLiteral("重量 (g):"), QString::number(details.weightG, 'f', 1));
    addField(QStringLiteral("条码:"), details.barcode);
    addField(QStringLiteral("合格判定:"), details.qualification);
    addField(QStringLiteral("本车重量差 (g):"), QString::number(details.weightDifferenceG, 'f', 1));
    addField(QStringLiteral("序列号:"), details.serialNumber);
    addField(QStringLiteral("订单号:"), details.orderNumber);

    QDialogButtonBox *buttons = new QDialogButtonBox(this);
    QPushButton *addNgBtn = buttons->addButton(QStringLiteral("添加到NG"), QDialogButtonBox::ActionRole);
    QPushButton *closeBtn = buttons->addButton(QStringLiteral("关闭"), QDialogButtonBox::RejectRole);

    connect(addNgBtn, &QPushButton::clicked, this, &SlotDialog::onAddToNgClicked);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::reject);

    layout->addRow(buttons);
}

void SlotDialog::onAddToNgClicked()
{
    m_addToNgRequested = true;
    accept();
}
