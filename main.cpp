#include "ErrorLookupDialog.h"
#include <clocale>
#include <QApplication>
#include <QTranslator>
#include <QLibraryInfo>

using namespace Qt::StringLiterals;

int main(int argc, char *argv[])
{
    setlocale(LC_ALL, "");
    QApplication a(argc, argv);
    
    QTranslator translator;
    QString translatorFileName = QString("qt_%1").arg(QLocale().name());
    QString translationPath = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
    if (translator.load(translatorFileName, translationPath)) {
        QCoreApplication::installTranslator(&translator);
    } else {
        qWarning() << "默认翻译加载失败";
    }
    
    ErrorLookupDialog w;
    w.show();
    return QApplication::exec();
}
