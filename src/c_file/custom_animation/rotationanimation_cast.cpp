#include "rotationanimation_cast.h"
#include <cmath>


RotationAnimationCast::RotationAnimationCast(QObject *parent)
    : QQuickTransform(parent),
    m_angle(0),
    m_duration(1000),
    acselerator(0),
    step_now(0),
    speed_before(0),
    m_speed(0),
    m_centerX(0),
    m_centerY(0),
    step_target(0),
    animation(new QPropertyAnimation(this, "angle")),
    m_timer(new QTimer(this))
{
    animation->setLoopCount(-1);
    m_timer->setInterval(16);
}

qreal RotationAnimationCast::angle() const
{
    return m_angle;
}

void RotationAnimationCast::setAngle(qreal angle)
{
    if (m_angle != angle) {
        m_angle = angle;
        emit angleChanged();
        update();
    }
}
int RotationAnimationCast::duration() const
{
    return m_duration;
}

void RotationAnimationCast::setDuration(int duration)
{
    m_duration = duration;
}

int RotationAnimationCast::speed() const
{
    return m_speed;
}

void RotationAnimationCast::setSpeed(int speed)
{

    if ((m_speed / 100 * 20) >= abs(speed - m_speed) && speed != 0) return;

    speed_before = m_speed;
    m_speed = speed;
    calculate_steps();
    if(animation->state() == QAbstractAnimation::Running){ animation->stop();}
    m_angle = std::fmod(m_angle, 360.0);
    if(acselerator > 0)
    {
        connect(m_timer, &QTimer::timeout, this, & RotationAnimationCast::incremente_step);
        m_timer->start();
    }
    else
    {
        connect(m_timer, &QTimer::timeout, this, & RotationAnimationCast::decremente_step);
        m_timer->start();
    }
    emit speedChanged(); // DELETE AFTER SHOW ABOUT F*KING QML BINDS!
}

void RotationAnimationCast::applyTo(QMatrix4x4 *matrix) const
{
    matrix->translate(m_centerX, m_centerY);
    matrix->rotate(m_angle, 0, 0, 1);
    matrix->translate(-m_centerX, -m_centerY);
}

void RotationAnimationCast::start()
{
}

void RotationAnimationCast::setCenterX(qreal centerX) {
    if (m_centerX != centerX) {
        m_centerX = centerX;
        emit centerXChanged();
    }
}

qreal RotationAnimationCast::centerY() const { return m_centerY; }

void RotationAnimationCast::setCenterY(qreal centerY) {
    if (m_centerY != centerY) {
        m_centerY = centerY;
        emit centerYChanged();
    }
}

void RotationAnimationCast::run_animation()
{
    if(m_speed == 0) return;
    animation->setDuration(m_duration);
    animation->setStartValue(m_angle);
    animation->setEndValue(m_angle + 360);
    animation->start();
}

void RotationAnimationCast::incremente_step()
{
    step_now += acselerator;
    setAngle(m_angle + step_now);
    if(step_now > step_target)
    {
        m_timer->stop();
        disconnect(m_timer, &QTimer::timeout, this, & RotationAnimationCast::incremente_step);
        if(m_speed != 0) run_animation();
    }
}

void RotationAnimationCast::decremente_step()
{
    step_now += acselerator;
    setAngle(m_angle + step_now);
    if(step_now < step_target)
    {
        m_timer->stop();
        disconnect(m_timer, &QTimer::timeout, this, & RotationAnimationCast::decremente_step);
        if(m_speed != 0) run_animation();
    }
}

void RotationAnimationCast::calculate_steps()
{
    // 0.001090909
    double strs = m_speed / 55.0;
    if(m_speed != 0) m_duration = 1000.0 / strs;
    step_now = speed_before * 0.001090909;
    step_target = m_speed * 0.001090909;
    acselerator = (step_target - step_now) / 300;
}
