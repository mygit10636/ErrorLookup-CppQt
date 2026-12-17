#pragma once

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui { class ErrorLookupDialog; }
QT_END_NAMESPACE

class ErrorLookupDialog : public QDialog
{
    Q_OBJECT
    
public:
    explicit ErrorLookupDialog(QWidget *parent = nullptr);
    ~ErrorLookupDialog() override;
    
private slots:
    void onButtonBoxAccepted();
    
private:
    Ui::ErrorLookupDialog *ui;
};
