#ifndef CLOCK_H
#define CLOCK_H

#include <QWidget>
#include <QMouseEvent>
#include <QPoint>
#include <QTimer>

#include "config.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Clock;
}
QT_END_NAMESPACE

class Clock : public QWidget
{
    Q_OBJECT

public:
    explicit Clock(QWidget *parent = nullptr);
    ~Clock() override;

private:
    Ui::Clock *ui;

    QPoint m_posTarget;
    QPointF m_posPress;
    QTimer m_timer = QTimer(this);

    Config m_config;

    bool m_isDragging = false;
    bool m_isFixed = false;
    int m_fontSize;
    int prev_s;
    int prev_m;
    QString m_style;

    void updateClock();

    void toggleFixed();


protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

    void resizeEvent(QResizeEvent *event) override;
};
#endif // CLOCK_H
