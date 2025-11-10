#include "clock.h"

#include <iostream>

#include "ui_clock.h"

#include <QTime>
#include <QFontDatabase>

#include <chrono>

#include "config.h"

using namespace std::chrono_literals;


Clock::Clock(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Clock)
{
    ui->setupUi(this);
    updateClock();
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setWindowOpacity(0.5f);
    this->m_timer.setInterval(1s);
    this->m_timer.callOnTimeout([this]() {
        updateClock();
    });
    this->m_timer.start();

    Config config(FILE_CONF_CONFIG_JSON);
    int iFontId = QFontDatabase::addApplicationFont("./font/DigitalNumbers/DigitalNumbers.ttf");
    if (iFontId == -1) {
        qDebug("Failed to load font");
    } else {
        const QString fontName  = QFontDatabase::applicationFontFamilies(iFontId).at(0);
        const QFont font(fontName, 48);
        this->ui->labelTime->setFont(font);
    }

}

Clock::~Clock()
{
    delete ui;
}
void Clock::updateClock() const {
    QString h = QString("%1").arg(QTime::currentTime().hour(), 2, 10, QLatin1Char('0'));
    QString m = QString("%1").arg(QTime::currentTime().minute(), 2, 10, QLatin1Char('0'));
    this->ui->labelTime->setText(h + ":" + m);

}

void Clock::toggleFixed() {
    m_isFixed = !m_isFixed;
}

void Clock::mousePressEvent(QMouseEvent *event) {
    QWidget::mousePressEvent(event);
    if (m_isFixed) return;
    if(event->button() == Qt::LeftButton) {
        m_posPress = event->position();
        m_isDragging = true;
    }

}
void Clock::mouseDoubleClickEvent(QMouseEvent *event) {
    QWidget::mouseDoubleClickEvent(event);
    if(event->button() == Qt::LeftButton) {
        this->toggleFixed();
    }
}

void Clock::mouseMoveEvent(QMouseEvent *event) {
    QWidget::mouseMoveEvent(event);
    if(m_isDragging) {
        const QRect rect = QGuiApplication::primaryScreen()->availableGeometry();
        const QPointF desiredPos = event->globalPosition() - m_posPress;
        const int limitX = qBound(rect.left(), desiredPos.toPoint().x(), rect.right());
        const int limitY = qBound(rect.top(), desiredPos.toPoint().y(), rect.bottom());
        if (this->x() - this->width() >= rect.right() && this->y() - this->height() >= limitY) {
            event->ignore();
            return;
        }
        this->move(limitX, limitY);
    }
}

void Clock::mouseReleaseEvent(QMouseEvent *event) {
    QWidget::mouseReleaseEvent(event);
    m_isDragging = false;
}

