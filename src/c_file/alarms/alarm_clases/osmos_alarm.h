#pragma once
#include "alarm_handler_interface.h"

class OsmosAlarm : public AlarmHandlerInterface
{
public:
    // Уставки (редагуються тут, у формі їх немає)
    static constexpr double kRaiseMin = 11.0;   // аварія, якщо kRaiseMin <= value <= kRaiseMax
    static constexpr double kRaiseMax = 15.0;
    static constexpr double kClearBelow = 11.0; // скидання, якщо value < kClearBelow

    bool init(QJsonObject para) override {
        const QString tag = para["tag"].toString();
        if (tag.isEmpty()) {
            ScadaLogger::write("Осмос: пустий тег");
            return false;
        }
        m_tag = tag;

        const QString txt = para["alarmTxt"].toString();
        if (txt.isEmpty()) {
            ScadaLogger::write(QString("Осмос: пусте повідомлення: %1").arg(m_tag));
            return false;
        }
        m_alarmTxt = txt;

        if (para["type"].toString() != "OSMOS") {
            ScadaLogger::write(QString("Осмос: невірний тип: %1").arg(m_tag));
            return false;
        }
        m_type = AlarmType::OSMOS;
        return true;
    }

    AlarmResult handle(std::optional<double> value) override {
        const QString oldTxt = m_currenStateValueTxt;
        m_currVal = value;
        changeAlarmTxt();

        if (value) {
            if (!m_onAlarm && *value >= kRaiseMin && *value <= kRaiseMax) {
                m_onAlarm = true;
                ScadaLogger::write(QString("Аварійний стан: %1").arg(m_tag));
                return AlarmResult::Raised;
            }
            if (m_onAlarm && *value < kClearBelow) {
                m_onAlarm = false;
                ScadaLogger::write(QString("Припинення аварійного стану: %1").arg(m_tag));
                return AlarmResult::Cleared;
            }
        }
        // nullopt: стан аварії не чіпаємо, лише текст значення
        return oldTxt != m_currenStateValueTxt ? AlarmResult::ValueChanged : AlarmResult::None;
    }

    std::optional<QJsonObject> save() const override {
        QJsonObject para;
        para["tag"] = m_tag;
        para["alarmTxt"] = m_alarmTxt;
        para["type"] = "OSMOS";
        return para;
    }
};