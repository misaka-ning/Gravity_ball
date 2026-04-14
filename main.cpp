#include "gravity_ball.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Gravity_ball w;
    w.show();
    return a.exec();
}
