#ifndef CONFIG_H
#define CONFIG_H

#include <QObject>
#include <QFile>
#include "dirdefine.h"

class Config : public QObject
{
    Q_OBJECT
public:
    explicit Config(QObject *parent);

    explicit Config(const QString &source);

    ~Config();

    void setData(const QString &key, const QVariant &value);
    QVariantHash &getDataMap();

    void save();
    void load();

private:
    QVariantHash m_map;
    QFile m_cfg = QFile(DIR_CONF "/config.json");
signals:
};

#endif // CONFIG_H
