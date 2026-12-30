#pragma once
#include <QJsonObject>
#include "../../file_logger/ScadaLogger.h"


// *********************************
// потім можна буде розширятити. це для QML, щоб знала яке контекстне вікно грузити для конкретної реалізації.
// додавання кожної нової реалізації заставить мене розширювати цей енум.
// *********************************

// Future: оновлювати AlarmHandlerInterface::type
enum class AlarmType { Unknown, EQUAL, HYSTERESIS, OSMOS, AVERAGE };

enum class AlarmResult{
    None,
    ValueChanged,
    Raised,
    Cleared
};

struct AlarmState{
    QString tag;
    std::optional<double> currVal;
    bool alarmState;
    bool ignored = false;
    qint64 ignoredUntil = 0;
};

class AlarmHandlerInterface
{
public:
    AlarmHandlerInterface(){};
    virtual ~AlarmHandlerInterface() = default;

    bool hasAlarm() const {return m_onAlarm;} // для моделі
    const QString currenStateValueTxt() const {return m_currenStateValueTxt;} // для моделі
    const QString tag() const {return m_tag;} // для моделі
    const QString alarmTxt() const { return m_alarmTxt; }
    const QString type() const {
        switch (m_type) {
        case AlarmType::EQUAL:      return "EQUAL";
        case AlarmType::HYSTERESIS: return "HYSTERESIS";
        case AlarmType::OSMOS: return "OSMOS";
        case AlarmType::Unknown:    break;
        case AlarmType::AVERAGE: return "AVERAGE";
        }
        ScadaLogger::write(QString("Не вірний тип AlarmHandlerInterface, %1").arg(m_tag));
        return "WrongAlarmType";
    }
    // для фабрики, чи прийнято налаштування і чи можна працювати. це для збереження в масиви
    // як обробляти помилки ініціалізації будем потом думать, в файл будем писать чи ще щось...
    // ну і логування, ну то уже задача фабрики.
    virtual bool init(QJsonObject para) = 0;
    virtual std::optional<QJsonObject> save() const = 0;

    // обробник для початку сповіщення про аварію, для менеджера
    virtual AlarmResult handle(std::optional<double> value) = 0;

    // менеджер аварій збере стани старого списку аварій і присвоїть їх новому
    // видалені пропадуть, нові залишиться дефолтними, активні аварії збережуть свій стан
    AlarmState getState() const {
        return {m_tag, m_currVal, m_onAlarm, m_isIgnored, m_ignoredUntil};
    }
    void setState(const AlarmState& newState) {
        m_currVal = newState.currVal;
        changeAlarmTxt();
        m_onAlarm = newState.alarmState;
    }

    void changeAlarmTxt() {
        if(m_currVal) {
            m_currenStateValueTxt = QString("%1").arg(*m_currVal, 0, 'f', 2);
        } else {
            m_currenStateValueTxt = QString("####");
        }
    }

    // ігнор
    bool isIgnored() const { return m_isIgnored; }
    qint64 ignoredUntil() const { return m_ignoredUntil; }
    QString timeLeftTxt() const { return m_textTimeLeft; }

    void setIgnored(bool on) {
        m_isIgnored = on;
        if (!on) { m_ignoredUntil = 0; m_textTimeLeft.clear(); }
    }
    void setIgnoreUntil(qint64 secsSinceEpoch) { m_ignoredUntil = secsSinceEpoch; }

    // true, якщо текст змінився
    bool updateIgnoredTime(qint64 now) {
        if (!m_isIgnored) return false;
        const qint64 left = qMax<qint64>(0, m_ignoredUntil - now);
        const QString t = QStringLiteral("%1:%2:%3")
                              .arg(left / 3600)
                              .arg((left % 3600) / 60, 2, 10, QChar('0'))
                              .arg(left % 60, 2, 10, QChar('0'));
        if (t == m_textTimeLeft) return false;
        m_textTimeLeft = t;
        return true;
    }
protected:
    bool m_onAlarm = false;
    std::optional<double> m_currVal;
    QString m_currenStateValueTxt = "####";
    QString m_alarmTxt;
    QString m_tag;
    AlarmType m_type = AlarmType::Unknown;
    bool m_isIgnored = false;
    qint64 m_ignoredUntil = 0;
    QString m_textTimeLeft;
};

