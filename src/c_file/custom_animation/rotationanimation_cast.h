#include <QQuickTransform>
#include <QPropertyAnimation>
#include <QMatrix4x4>
#include <QTimer>

class RotationAnimationCast : public QQuickTransform {
    Q_OBJECT
    Q_PROPERTY(qreal angle READ angle WRITE setAngle NOTIFY angleChanged)
    Q_PROPERTY(int duration READ duration WRITE setDuration)
    Q_PROPERTY(int speed READ speed WRITE setSpeed NOTIFY speedChanged FINAL)
    Q_PROPERTY(qreal centerY READ centerY WRITE setCenterY NOTIFY centerYChanged FINAL)
    Q_PROPERTY(qreal centerX READ centerX WRITE setCenterX NOTIFY centerXChanged FINAL)

public:
    explicit RotationAnimationCast(QObject *parent = nullptr);

    Q_INVOKABLE qreal angle() const;
    void setAngle(qreal angle);

    Q_INVOKABLE int duration() const;
    void setDuration(int duration);

    int speed() const;
    Q_INVOKABLE void setSpeed(int speed);

    void applyTo(QMatrix4x4 *matrix) const override;

    Q_INVOKABLE void start();

    qreal centerX() const { return m_centerX; }
    void setCenterX(qreal centerX);

    qreal centerY() const;
    void setCenterY(qreal centerY);

signals:
    void angleChanged();
    void centerXChanged();
    void centerYChanged();
    void speedChanged();

private:
    qreal m_angle;
    double m_duration;
    int m_speed;
    int speed_before;

    qreal acselerator;
    qreal step_now;
    qreal step_target;

    qreal m_centerX;
    qreal m_centerY;

    QPropertyAnimation *animation;
    QTimer* m_timer;


private slots:
    void run_animation();
    void incremente_step();
    void decremente_step();
    void calculate_steps();
};
