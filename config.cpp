#include "config.h"
#include "dirdefine.h"
#include <QJsonObject>
#include <QFile>

Config::Config(QObject *parent) {
}

Config::Config() {
}

Config::~Config() {
    if (m_cfg.isOpen()) m_cfg.close();
}

QVariant &Config::getData(const QString &key) {
    return this->m_map[key];
}

void Config::setData(const QString &key, const QVariant &value) {
    this->m_map[key] = value;
}
void Config::save() {
    m_cfg.open(QIODevice::WriteOnly | QIODevice::Text);
    QJsonObject obj = QJsonObject::fromVariantHash(this->m_map);
    QJsonDocument doc = QJsonDocument(obj);
    m_cfg.write(doc.toJson());
    m_cfg.close();
}

void Config::load() {
    m_cfg.open(QIODevice::ReadOnly | QIODevice::Text);
    QJsonDocument doc = QJsonDocument::fromJson(m_cfg.readAll());
    m_map = doc.object().toVariantHash();
    m_cfg.close();
}
