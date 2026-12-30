#pragma once
#include "alarm_handler_interface.h"
#include <cmath>

enum class HysteresisMode { Heater, Cooler, Unknown };

class HysteresisAlarm : public AlarmHandlerInterface
{
public:
    bool init(QJsonObject para) override {
        const QString tag = para["tag"].toString();
        if (tag.isEmpty()) {
            ScadaLogger::write("Гістерезис: пустий тег");
            return false;
        }
        m_tag = tag;

        const QString txt = para["alarmTxt"].toString();
        if (txt.isEmpty()) {
            ScadaLogger::write(QString("Гістерезис: пусте повідомлення: %1").arg(m_tag));
            return false;
        }
        m_alarmTxt = txt;

        if (para["type"].toString() != "HYSTERESIS") {
            ScadaLogger::write(QString("Гістерезис: невірний тип: %1").arg(m_tag));
            return false;
        }
        m_type = AlarmType::HYSTERESIS;

        const QString mode = para["mode"].toString();
        if (mode == "HEATER")      m_mode = HysteresisMode::Heater;
        else if (mode == "COOLER") m_mode = HysteresisMode::Cooler;
        else {
            ScadaLogger::write(QString("Гістерезис: невірний режим: %1").arg(m_tag));
            return false;
        }

        if (!para["setPoint"].isDouble() || !std::isfinite(para["setPoint"].toDouble())) {
            ScadaLogger::write(QString("Гістерезис: невірна уставка: %1").arg(m_tag));
            return false;
        }
        m_setPoint = para["setPoint"].toDouble();

        const double delta = para["delta"].toDouble(-1.0);
        if (!para["delta"].isDouble() || !std::isfinite(delta) || delta < 0.0) {
            ScadaLogger::write(QString("Гістерезис: невірна дельта (потрібно >= 0): %1").arg(m_tag));
            return false;
        }
        m_delta = delta;
        return true;
    }

    AlarmResult handle(std::optional<double> value) override {
        const QString oldTxt = m_currenStateValueTxt;
        m_currVal = value;
        changeAlarmTxt();

        if (value) {
            const bool low  = *value < m_setPoint - m_delta;
            const bool high = *value > m_setPoint + m_delta;
            const bool heater = m_mode == HysteresisMode::Heater;

            const bool trigger = heater ? low  : high;   // вхід в аварію
            const bool release = heater ? high : low;    // вихід з аварії

            bool now = m_onAlarm;          // у зоні гістерезису стан тримається
            if (trigger)      now = true;
            else if (release) now = false;

            if (now != m_onAlarm) {
                m_onAlarm = now;
                ScadaLogger::write(QString(now ? "Аварійний стан: %1" : "Припинення аварійного стану: %1").arg(m_tag));
                return now ? AlarmResult::Raised : AlarmResult::Cleared;
            }
        }
        // nullopt: стан аварії не чіпаємо, лише текст значення
        return oldTxt != m_currenStateValueTxt ? AlarmResult::ValueChanged : AlarmResult::None;
    }

    std::optional<QJsonObject> save() const override {
        if (m_mode == HysteresisMode::Unknown) {
            ScadaLogger::write(QString("Неможливий режим при збереженні \"HYSTERESIS\": %1").arg(m_tag));
            return std::nullopt;
        }
        QJsonObject para;
        para["tag"] = m_tag;
        para["alarmTxt"] = m_alarmTxt;
        para["type"] = "HYSTERESIS";
        para["mode"] = m_mode == HysteresisMode::Heater ? "HEATER" : "COOLER";
        para["setPoint"] = m_setPoint;
        para["delta"] = m_delta;
        return para;
    }

private:
    double m_setPoint = 0.0;
    double m_delta = 0.0;
    HysteresisMode m_mode = HysteresisMode::Unknown;
};