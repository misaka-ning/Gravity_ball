#include "gravity_ball.h"
#include "./ui_gravity_ball.h"
#include <QTimer>
#include <QDebug>
#include <QResizeEvent>
#include <QPainter>

Gravity_ball::Gravity_ball(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Gravity_ball)
{
    ui->setupUi(this);

    resize(400, 600);

    // 设置背景色为白色
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setPalette(pal);
    setAutoFillBackground(true);

    MyBallInit();

    // 创建定时器
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &Gravity_ball::updateAnimation);
    m_timer->start(16);  // 约60FPS

    m_settingsDialog = new SettingsDialog(this);

    connect(ui->LaunchButton, &QPushButton::clicked, this, &Gravity_ball::LaunchBall);
    connect(ui->ResetButton, &QPushButton::clicked, this, &Gravity_ball::ResetBall);
    connect(ui->MysetButton, &QPushButton::clicked, this, &Gravity_ball::openSettings);
}

Gravity_ball::~Gravity_ball()
{
    if(m_timer && m_timer->isActive())
    {
        m_timer->stop();
    }
    delete m_settingsDialog;  // 清理设置对话框
    delete ui;
}

// 绘图函数
void Gravity_ball::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    // 初始化画图QPainter类
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // 绘制小球
    QRadialGradient gradient(m_MyBall_x, m_MyBall_y, m_MyBall_r);
    gradient.setColorAt(0, QColor(255, 100, 100));  // 中心亮红色
    gradient.setColorAt(1, QColor(200, 0, 0));      // 边缘暗红色

    painter.setBrush(gradient);
    painter.setPen(QPen(Qt::darkRed, 2));
    painter.drawEllipse(QPointF(m_MyBall_x, m_MyBall_y), m_MyBall_r, m_MyBall_r);

    // 绘制小球阴影
    painter.setBrush(QColor(0, 0, 0, 50));
    painter.setPen(Qt::NoPen);
    // 计算阴影缩放系数，小球高度越高，阴影应该越大
    qreal f = (((m_MyGround_h - m_MyBall_r) - m_MyBall_y) * 0.95/ (m_MyGround_h - m_MyBall_r)) + 0.5;
    painter.drawEllipse(QPointF(m_MyBall_x, m_MyGround_h + 5), (m_MyBall_r * 0.9) * f, (m_MyBall_r * 0.2) * f);  // 绘制椭圆阴影
}

// 当窗口大小改变会触发该函数。构造窗口时也会默认调用一次该函数。
// 当然调用update()也会强制触发该函数。
void Gravity_ball::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    // 更新地面位置（窗口底部）
    m_MyGround_h = height() - m_MyBall_r;

    // 计算小球中心X坐标（窗口水平居中）
    m_MyBall_x = width() / 2.0;
}

void Gravity_ball::updateAnimation()
{
    updataLabel();

    if (m_isStopped) {
        if(qAbs(height() - m_MyBall_y - 2 * m_MyBall_r) > 1) m_isStopped = false;
        return;
    }

    m_MyBall_v += m_Gravity;   // 应用加速度，匀加速运动
    m_MyBall_y += m_MyBall_v;  // 应用重力，根据速度增加坐标

    if(m_MyBall_y > m_MyGround_h - m_MyBall_r)     // 判断触碰到地板
    {
        float penetration = m_MyBall_y - (m_MyGround_h - m_MyBall_r);
        m_MyBall_y = m_MyGround_h - m_MyBall_r - penetration;

        // 应用阻尼系数
        m_MyBall_v = -m_MyBall_v * m_damping;

        // 只有当阻尼系数 < 1 时才检查停止条件
        if (m_damping < 0.999f) { // 使用容差值
            // 更宽松的停止条件
            if (qAbs(m_MyBall_v) < m_Gravity && qAbs(penetration) < 10.0f) {
                m_MyBall_v = 0;
                m_MyBall_y = m_MyGround_h - m_MyBall_r;
                m_isStopped = true;
            }
        }

        // // 如果速度很小，停止动画
        // if (qAbs(m_MyBall_v) < 0.1) {
        //     m_MyBall_v = 0;
        //     m_MyBall_y = m_MyGround_h - m_MyBall_r;
        //     m_isStopped = true;
        // }

        // // 避免穿模,并补偿超出部分，这样在阻尼系数为1时才会永久反弹
        // m_MyBall_y = (m_MyGround_h - m_MyBall_r) + (m_MyBall_y - m_MyGround_h - m_MyBall_r);
        // m_MyBall_v = -m_MyBall_v * m_damping;     // 应用阻尼系数，反弹
    }

    // 触发重绘
    update();
}

void Gravity_ball::MyBallInit()
{
    // 初始化小球性质
    m_MyBall_r = 20.0;
    m_MyBall_v = 0.0;
    m_MyBall_y = m_MyBall_r;
    m_MyBall_x = width() / 2;

    m_gradient =  QRadialGradient(m_MyBall_x, m_MyBall_y, m_MyBall_r);
    m_gradient.setColorAt(0, QColor(255, 100, 100));  // 中心亮红色
    m_gradient.setColorAt(1, QColor(200, 0, 0));      // 边缘暗红色
    m_isStopped = false;

    // 初始化物理性质
    m_LaunchIntensity = 50;
    m_Gravity = 0.98;
    m_damping = 0.80;   // 阻尼系数大一点可以弹的久一点，比较好玩(*´∀`)~♥
}

void Gravity_ball::updataLabel()
{
    // 更新状态框
    ui->vlabel->setText(QString::number(-m_MyBall_v, 'f', 3));
    ui->ylabel->setText(QString::number(height() - m_MyBall_y - 2 * m_MyBall_r, 'f', 3));
    ui->glabel->setText(QString::number(m_Gravity, 'f', 3));
    ui->zlabel->setText(QString::number(m_damping, 'f', 3));
}

void Gravity_ball::LaunchBall()
{
    m_MyBall_v = -qAbs(m_LaunchIntensity); // 确保是向上的速度
    m_isStopped = false;
}

void Gravity_ball::ResetBall()
{
    m_MyBall_y = m_MyGround_h - m_MyBall_r;
    m_MyBall_v = 0.0;
    m_isStopped = true;
    update();
}

void Gravity_ball::openSettings()
{
    m_settingsDialog->setGravity(m_Gravity);
    m_settingsDialog->setLaunchIntensity(m_LaunchIntensity);
    m_settingsDialog->setdamping(m_damping);

    // 使用exec()而不是show()来等待对话框关闭
    if (m_settingsDialog->exec() == QDialog::Accepted) {
        // 获取用户设置的值
        m_Gravity = m_settingsDialog->getGravity();
        m_damping = m_settingsDialog->getDamping();
        m_LaunchIntensity = m_settingsDialog->getLaunchIntensity();

        qDebug() << "更新设置 - 重力:" << m_Gravity << "阻尼:" << m_damping << "发射力度:" << m_LaunchIntensity;
    }
}
