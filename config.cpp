#include "config.h"
#include "dirdefine.h"
#include <QJsonObject>
#include <QFile>

Config::Config(QObject *parent) {
}

Config::Config(const QString &source) {
    m_cfg.setFileName(source);
    m_cfg.open(QIODevice::ReadWrite);
}

Config::~Config() {
    m_cfg.close();
}

QVariantHash &Config::getDataMap() {
    return this->m_map;
}

void Config::setData(const QString &key, const QVariant &value) {
    this->m_map[key] = value;
}
void Config::save() {
    QJsonObject obj = QJsonObject::fromVariantHash(this->m_map);
    QJsonDocument doc = QJsonDocument(obj);
    m_cfg.write(doc.toJson());
}

void Config::load() {
    QJsonDocument doc = QJsonDocument::fromJson(m_cfg.readAll());
    m_map = doc.object().toVariantHash();
}
