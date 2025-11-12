#ifndef DIRDEFINE_H
#define DIRDEFINE_H
#include <QString>
#include <QDir>

/**
 * dir tree
 * ./-
 *   |-bin/
 *   |   |-clock.exe
 *   |-conf/
 *   |   |-clock/
 *   |      |-styles/
 *   |      |-config.json
 */
#define DIR_INSTALL "../"
// Relative to DIR_INSTALL
#define DIR_CONF "../conf/clock"
#define DIR_CONF_STYLES "../conf/clock/styles"
#define FILE_CONF_CONFIG_JSON "../conf/clock/config.json"


QString toAbsolutePath(const QString& relativePath);
QString getStylePath(const QString& name);



#endif // DIRDEFINE_H
