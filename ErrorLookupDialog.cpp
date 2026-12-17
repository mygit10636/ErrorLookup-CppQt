#include "ErrorLookupDialog.h"
#include "ui_ErrorLookupDialog.h"
#include <QRegularExpressionValidator>
#ifdef Q_OS_WIN
#include <Windows.h>
#elif defined(Q_OS_LINUX)
#include <unistd.h>
#endif

ErrorLookupDialog::ErrorLookupDialog(QWidget *parent)
: QDialog(parent)
, ui(new Ui::ErrorLookupDialog)
{
    ui->setupUi(this);
    ui->lineEdit->setValidator(new QRegularExpressionValidator(QRegularExpression(R"(\d*)"), this));
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &ErrorLookupDialog::onButtonBoxAccepted);
}

ErrorLookupDialog::~ErrorLookupDialog()
{
    delete ui;
}


void ErrorLookupDialog::onButtonBoxAccepted()
{
    #ifdef Q_OS_WIN
    DWORD errorCode = ui->lineEdit->text().toLongLong();
    LPWSTR errorStr;
    DWORD n = FormatMessageW(
        FORMAT_MESSAGE_FROM_SYSTEM |
        FORMAT_MESSAGE_ALLOCATE_BUFFER |
        FORMAT_MESSAGE_IGNORE_INSERTS,
        nullptr,
        errorCode,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPWSTR)&errorStr,
        0,
        nullptr
    );
    if(n) {
        ui->textEdit->setText(QString(errorStr));
        LocalFree(errorStr);
    } else {
        ui->textEdit->setText("无法获取错误代码");
    }
    #elif defined(Q_OS_LINUX)
    int errorCode = ui->lineEdit->text().toLongLong();
    ui->textEdit->setText(strerror(errorCode));
    #else
    #error "该平台不受支持"
    #endif
}

