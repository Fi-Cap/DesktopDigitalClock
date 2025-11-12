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
    explicit Config();

    ~Config() override;

    QVariant &getData(const QString &key);

    void setData(const QString &key, const QVariant &value);
    void save();
    void load();

private:
    QVariantHash m_map;
    QFile m_cfg = QFile(FILE_CONF_CONFIG_JSON);
signals:
};

#endif // CONFIG_H
