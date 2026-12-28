#ifndef VISUALIZATIONSLOTLABEL_H
#define VISUALIZATIONSLOTLABEL_H

#include <QLabel>
#include <QString>

/** 可视化槽位：居中多行文字、PLC 判定色与重量极值蓝框 */
class VisualizationSlotLabel : public QLabel
{
    Q_OBJECT

public:
    explicit VisualizationSlotLabel(QWidget *parent = nullptr);

    /** 状态：空、ok(绿)、alarm(红) */
    void setDeviationState(const QString &state);
    QString deviationState() const { return m_deviationState; }
    void setWeightExtreme(bool on);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QColor textColorForState() const;

    bool m_weightExtreme = false;
    QString m_deviationState;
};

#endif
