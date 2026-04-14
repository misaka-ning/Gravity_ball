#ifndef GRAVITY_BALL_H
#define GRAVITY_BALL_H

#include <QMainWindow>
#include "settingsdialog.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Gravity_ball;
}
QT_END_NAMESPACE

class Gravity_ball : public QMainWindow
{
    Q_OBJECT

public:
    Gravity_ball(QWidget *parent = nullptr);
    ~Gravity_ball();

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void updateAnimation();
    void LaunchBall();
    void ResetBall();
    void openSettings();

private:
    Ui::Gravity_ball *ui;
    qreal m_MyBall_r;            // 小球半径
    qreal m_MyBall_x;            // 小球横坐标
    qreal m_MyBall_y;            // 小球纵坐标
    qreal m_MyBall_v;            // 小球速度
    QRadialGradient m_gradient;  // 小球渐变色
    bool m_isStopped;            // 停止标志位

    qreal m_Gravity;             // 重力加速度
    qreal m_damping;             // 阻尼系数
    qreal m_LaunchIntensity;     // 发射力度

    qreal m_MyGround_h;          // 地面高度
    QTimer *m_timer;             // 动画定时器

    SettingsDialog *m_settingsDialog; // 设置窗口指针

    void MyBallInit();
    void updataLabel();
};
#endif // GRAVITY_BALL_H
