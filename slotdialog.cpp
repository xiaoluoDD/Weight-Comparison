#include "slotdialog.h"
#include <QFormLayout>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QLabel>

SlotDialog::SlotDialog(const QString &vehicleModel, double weightG, const QString &barcode,
                       QWidget *parent)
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
    addField(QStringLiteral("车型:"), vehicleModel);
    addField(QStringLiteral("重量 (g):"), QString::number(weightG, 'f', 1));
    addField(QStringLiteral("条码:"), barcode);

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
