#include "settingsdialog.h"
#include "ui_settingsdialog.h"
#include <QString>
#include <QDebug>
#include <QMessageBox>
#include <QPushButton>

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SettingsDialog)
    , m_setGravity(0.98)
    , m_setdamping(0.80)
    , m_setLaunchIntensity(50.0)
{
    ui->setupUi(this);

    // 设置窗口属性
    setWindowTitle("Settings");
    setFixedSize(500, 400);

    // QDialog 默认就是对话框，不需要设置窗口标志
    // 初始化UI显示

    // 连接按钮信号槽
    if (ui->okButton) {
        connect(ui->okButton, &QPushButton::clicked, this, &SettingsDialog::onApplyButtonClicked);
    }

    if (ui->okButton) {
        connect(ui->okButton, &QPushButton::clicked, this, &SettingsDialog::onOkButtonClicked);
    }

    if (ui->cancelButton) {
        connect(ui->cancelButton, &QPushButton::clicked, this, &SettingsDialog::onCancelButtonClicked);
    }
}

SettingsDialog::~SettingsDialog()
{
    delete ui;
}

void SettingsDialog::setGravity(qreal x)
{
    m_setGravity = x;
    updateUI();
}

void SettingsDialog::setdamping(qreal x)
{
    m_setdamping = x;
    updateUI();
}

void SettingsDialog::setLaunchIntensity(qreal x)
{
    m_setLaunchIntensity = x;
    updateUI();
}

qreal SettingsDialog::getGravity() const
{
    bool ok;
    qreal value = ui->gravitylineEdit->text().toDouble(&ok);
    return ok ? value : m_setGravity;
}

qreal SettingsDialog::getDamping() const
{
    bool ok;
    qreal value = ui->dampinglineEdit->text().toDouble(&ok);
    return ok ? value : m_setdamping;
}

qreal SettingsDialog::getLaunchIntensity() const
{
    bool ok;
    qreal value = ui->intensitylineEdit->text().toDouble(&ok);
    return ok ? value : m_setLaunchIntensity;
}

void SettingsDialog::updateUI()
{
    ui->gravitylineEdit->setText(QString::number(m_setGravity));
    ui->dampinglineEdit->setText(QString::number(m_setdamping));
    ui->intensitylineEdit->setText(QString::number(m_setLaunchIntensity));
}

void SettingsDialog::onApplyButtonClicked()
{
    // 验证输入
    bool gravityOk, dampingOk, intensityOk;
    qreal gravity = ui->gravitylineEdit->text().toDouble(&gravityOk);
    qreal damping = ui->dampinglineEdit->text().toDouble(&dampingOk);
    qreal intensity = ui->intensitylineEdit->text().toDouble(&intensityOk);

    if (!gravityOk || !dampingOk || !intensityOk) {
        QMessageBox::warning(this, "输入错误", "请输入有效的数值！");
        return;
    }

    // 更新成员变量
    m_setGravity = gravity;
    m_setdamping = damping;
    m_setLaunchIntensity = intensity;

    qDebug() << "设置已应用 - 重力:" << m_setGravity << "阻尼:" << m_setdamping << "发射力度:" << m_setLaunchIntensity;
}

void SettingsDialog::onOkButtonClicked()
{
    // 验证输入
    bool gravityOk, dampingOk, intensityOk;
    qreal gravity = ui->gravitylineEdit->text().toDouble(&gravityOk);
    qreal damping = ui->dampinglineEdit->text().toDouble(&dampingOk);
    qreal intensity = ui->intensitylineEdit->text().toDouble(&intensityOk);

    if(gravity < 0)  gravityOk = false;
    if(gravity > 10) gravityOk = false;
    if(damping > 2)  dampingOk = false;

    if (!gravityOk || !dampingOk || !intensityOk) {
        QMessageBox::warning(this, "输入错误", "请输入有效的数值！");
        return;
    }

    // 更新成员变量
    m_setGravity = gravity;
    m_setdamping = damping;
    m_setLaunchIntensity = intensity;

    // 接受对话框
    accept();
}

void SettingsDialog::onCancelButtonClicked()
{
    // 拒绝对话框
    reject();
}
