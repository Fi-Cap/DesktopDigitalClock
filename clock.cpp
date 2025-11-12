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
    , ui(new Ui::Clock) {
    m_config.load();
    m_fontSize = m_config.getData("font.size").toInt();
    m_isFixed = m_config.getData("isFixed").toBool();
    m_style = m_config.getData("style").toString();
    ui->setupUi(this);
    this->move(m_config.getData("window.x").toInt(), m_config.getData("window.y").toInt());
    updateClock();
    this->resize(m_config.getData("window.width").toInt(), m_config.getData("window.height").toInt());
    this->setWindowFlag(Qt::FramelessWindowHint, true);
    this->setWindowOpacity(m_config.getData("window.Opacity").toFloat());
    this->setWindowFlag(Qt::WindowStaysOnTopHint, true);

    ui->labelBack->setText("88:88:88");

    QFile style(getStylePath(m_style));
    style.open(QIODevice::ReadOnly);
    this->setStyleSheet(QString(style.readAll()).arg(m_fontSize));

    this->m_timer.setInterval(250ms);
    this->m_timer.callOnTimeout([this]() {
        updateClock();
    });
    this->m_timer.start();

    int iFontId = QFontDatabase::addApplicationFont("../font/DigitalNumbers/DigitalNumbers.ttf");
    if (iFontId == -1) {
        qDebug("Failed to load font");
    } else {
        const QString fontName  = QFontDatabase::applicationFontFamilies(iFontId).at(0);
        const QFont font(fontName, m_fontSize);
        this->ui->labelTime->setFont(font);
    }



}

Clock::~Clock() {
    m_config.save();
    delete ui;
}
void Clock::updateClock() {
    const int h = QTime::currentTime().hour();
    const int m = QTime::currentTime().minute();
    const int s = QTime::currentTime().second();
    this->ui->labelTime->setText(
        QString("%1").arg(h, 2, 10, QLatin1Char('0')) +
        (prev_m == m ? ":" : " ") +
        QString("%1").arg(m, 2, 10, QLatin1Char('0')) +
        (prev_s == s ? ":" : " ") +
        QString("%1").arg(s, 2, 10, QLatin1Char('0'))
    );

    prev_m = m;
    prev_s = s;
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
        QRect rect = QGuiApplication::primaryScreen()->availableGeometry();
        QPointF pos = event->globalPosition();
        pos -= m_posPress;
        int limitX = pos.x(), limitY = pos.y();
        if (pos.x() < 0) limitX = 0;
        if (pos.y() < 0) limitY = 0;
        if (pos.x() > rect.width() - this->width()) limitX = rect.width() - this->width();
        if (pos.y() > rect.height() - this->height()) limitY = rect.height() - this->height();
        this->move(limitX, limitY);

        m_config.setData("window.x", limitX);
        m_config.setData("window.y", limitY);

    }
}

void Clock::mouseReleaseEvent(QMouseEvent *event) {
    QWidget::mouseReleaseEvent(event);
    m_isDragging = false;
}

void Clock::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    ui->labelTime->resize(event->size());
    ui->labelBack->resize(event->size());
    m_config.setData("font.size", ui->labelTime->font().pointSize());
    m_config.setData("window.height", QVariant{event->size().height()});
    m_config.setData("window.width", QVariant{event->size().width()});
}

