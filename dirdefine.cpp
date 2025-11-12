//
// Created by Fi-Cap on 2025/11/8.
//

#include "dirdefine.h"

QDir installDir = QDir(DIR_INSTALL);
QDir configDir = QDir(DIR_CONF);

QString toAbsolutePath(const QString& relativePath) {
    return installDir.absoluteFilePath(relativePath);
}

QString getStylePath(const QString &name) {
    return configDir.absoluteFilePath(name + ".qss");
}
