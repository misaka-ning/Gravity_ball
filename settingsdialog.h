#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>  // 改为 QDialog

namespace Ui {
class SettingsDialog;
}

class SettingsDialog : public QDialog  // 改为继承 QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget *parent = nullptr);
    ~SettingsDialog();

    void setGravity(qreal x);
    void setdamping(qreal x);
    void setLaunchIntensity(qreal x);

    // 添加获取值的方法
    qreal getGravity() const;
    qreal getDamping() const;
    qreal getLaunchIntensity() const;

private slots:
    void onApplyButtonClicked();
    void onOkButtonClicked();  // 确定按钮
    void onCancelButtonClicked();  // 取消按钮

private:
    void updateUI();

private:
    Ui::SettingsDialog *ui;
    qreal m_setGravity;
    qreal m_setdamping;
    qreal m_setLaunchIntensity;
};

#endif // SETTINGSDIALOG_H
