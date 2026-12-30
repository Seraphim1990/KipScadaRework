#pragma once
#include "alarm_handler_interface.h"
#include <cmath>
#include <vector>

class AverageAlarm : public AlarmHandlerInterface
{
public:
    enum class Mode { Heater, Cooler, Unknown };

    static constexpr int kMaxWindow = 1000;

    bool init(QJsonObject para) override {
        const QString tag = para["tag"].toString();
        if (tag.isEmpty()) { ScadaLogger::write("Середнє: пустий тег"); return false; }
        m_tag = tag;

        const QString txt = para["alarmTxt"].toString();
        if (txt.isEmpty()) {
            ScadaLogger::write(QString("Середнє: пусте повідомлення: %1").arg(m_tag));
            return false;
        }
        m_alarmTxt = txt;

        if (para["type"].toString() != "AVERAGE") {
            ScadaLogger::write(QString("Середнє: невірний тип: %1").arg(m_tag));
            return false;
        }
        m_type = AlarmType::AVERAGE;

        const QString mode = para["mode"].toString();
        if (mode == "HEATER")      m_mode = Mode::Heater;
        else if (mode == "COOLER") m_mode = Mode::Cooler;
        else {
            ScadaLogger::write(QString("Середнє: невірний режим: %1").arg(m_tag));
            return false;
        }

        if (!para["setPoint"].isDouble() || !std::isfinite(para["setPoint"].toDouble())) {
            ScadaLogger::write(QString("Середнє: невірна уставка: %1").arg(m_tag));
            return false;
        }
        m_setPoint = para["setPoint"].toDouble();

        const double delta = para["delta"].toDouble(-1.0);
        if (!para["delta"].isDouble() || !std::isfinite(delta) || delta < 0.0) {
            ScadaLogger::write(QString("Середнє: невірна дельта: %1").arg(m_tag));
            return false;
        }
        m_delta = delta;

        const int window = para["window"].toInt(0);
        if (!para["window"].isDouble() || window < 1 || window > kMaxWindow) {
            ScadaLogger::write(QString("Середнє: невірне вікно (1..%1): %2").arg(kMaxWindow).arg(m_tag));
            return false;
        }
        m_window = window;
        m_buf.assign(m_window, 0.0);
        m_idx = 0;
        m_count = 0;
        m_currVal = 0.0;       // компроміс: до першого виміру показуємо 0
        changeAlarmTxt();
        return true;
    }

    AlarmResult handle(std::optional<double> value) override {
        if (!value) return AlarmResult::None;      // nullopt ігноруємо повністю

        const QString oldTxt = m_currenStateValueTxt;

        // Явний каст значення
        m_buf[m_idx] = static_cast<double>(*value);

        // Безпечне обчислення індексу та кількості через size_t
        m_idx = (m_idx + 1) % m_buf.size();
        if (m_count < m_buf.size()) {
            ++m_count;
        }

        double sum = 0.0;
        for (size_t i = 0; i < m_count; ++i) {
            sum += m_buf[i];
        }

        // Явний каст кількості до double для правильного ділення
        const double avg = sum / static_cast<double>(m_count);

        m_currVal = avg;
        changeAlarmTxt();

        // Порівняння розмірів з урахуванням однакових типів (size_t)
        if (m_count == m_buf.size()) {
            const bool heater  = (m_mode == Mode::Heater);
            const bool low     = avg < (m_setPoint - m_delta);
            const bool high    = avg > (m_setPoint + m_delta);
            const bool trigger = heater ? low  : high;
            const bool release = heater ? high : low;

            bool now = m_onAlarm;
            if (trigger)        now = true;
            else if (release)   now = false;

            if (now != m_onAlarm) {
                m_onAlarm = now;
                ScadaLogger::write(QString(now ? "Аварійний стан: %1" : "Припинення аварійного стану: %1").arg(m_tag));
                return now ? AlarmResult::Raised : AlarmResult::Cleared;
            }
        }
        return oldTxt != m_currenStateValueTxt ? AlarmResult::ValueChanged : AlarmResult::None;
    }

    std::optional<QJsonObject> save() const override {
        if (m_mode == Mode::Unknown) {
            ScadaLogger::write(QString("Неможливий режим при збереженні \"AVERAGE\": %1").arg(m_tag));
            return std::nullopt;
        }
        QJsonObject para;
        para["tag"] = m_tag;
        para["alarmTxt"] = m_alarmTxt;
        para["type"] = "AVERAGE";
        para["mode"] = m_mode == Mode::Heater ? "HEATER" : "COOLER";
        para["setPoint"] = m_setPoint;
        para["delta"] = m_delta;
        para["window"] = m_window;
        return para;
    }

private:
    double m_setPoint = 0.0;
    double m_delta = 0.0;
    int m_window = 1;
    Mode m_mode = Mode::Unknown;
    std::vector<double> m_buf;
    size_t m_idx = 0;
    size_t m_count = 0;
};