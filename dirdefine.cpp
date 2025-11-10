//
// Created by Fi-Cap on 2025/11/8.
//

#include "dirdefine.h"

QDir installDir = QDir(DIR_INSTALL);

QString toAbsolutePath(const QString& relativePath) {
    return installDir.absoluteFilePath(relativePath);
}
