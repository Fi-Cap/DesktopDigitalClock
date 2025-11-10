#ifndef CLOCK_H
#define CLOCK_H

#include <QWidget>
#include <QMouseEvent>
#include <QPoint>
#include <QTimer>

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
    bool m_isDragging = false;
    bool m_isFixed = false;

    void updateClock() const;


    void toggleFixed();


protected:
    void mousePressEvent(QMouseEvent *event) override;

    void mouseDoubleClickEvent(QMouseEvent *event) override;

    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
};
#endif // CLOCK_H
