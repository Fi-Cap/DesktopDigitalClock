#include "clock.h"

#include <QApplication>
#include <QDir>
#include <dirdefine.h>

void checkEnv() {
    for (const auto dir: {DIR_CONF}) {
        if (QDir d(toAbsolutePath(dir)); !d.exists()) {
            // ReSharper disable once CppExpressionWithoutSideEffects
            // I don't know why it would marked 'WithoutSideEffects'
            d.mkpath(toAbsolutePath(dir));
        }
    }
    for (const auto& filename: QStringList{FILE_CONF_CONFIG_JSON}) {
        if (!QFile::exists(filename)) {
            QFile(toAbsolutePath(FILE_CONF_CONFIG_JSON)).write("{}");
        }
    }
}

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    checkEnv();
    Clock w;
    w.show();
    return a.exec();
}
