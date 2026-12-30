#pragma once

#include "alarm_handler_interface.h"

enum class EqualState{
    EQ, // має бути рівним
    NOT_EQ, // має бути не рівним
    UNKNOWN
};

class EqualAlarm: public AlarmHandlerInterface
{
public:
    EqualAlarm(): AlarmHandlerInterface(){};

    bool init(QJsonObject para) override {

        if (auto tag = para["tag"].toString(); !tag.isNull() && !tag.isEmpty()) {
            m_tag = tag;
        } else {
            ScadaLogger::write(QString("Пустий чи неіснуючий тег аварії"));
            return false;
        }

        if (auto alTxt = para["alarmTxt"].toString(); !alTxt.isNull() && !alTxt.isEmpty()) {
            m_alarmTxt = alTxt;
        } else {
            ScadaLogger::write(QString("Пусте чи неіснуюче повідомлення аварії: %1").arg(m_tag));
            return false;
        }
        // перші 2-ва можна було б винести і в окрему функцію в інтерфейсі...
        if (auto ty = para["type"].toString(); !ty.isNull() && ty == "EQUAL") {
            m_type = AlarmType::EQUAL;
        } else {
            // якщо таке буде, то у мене капітальні проблеми з фабрикою...
            ScadaLogger::write(QString("Невірний чи не існуючий тип аварії: %1").arg(m_tag));
            return false;
        }
        bool noLogic = false;
        if (auto logic = para["logic"].toString(); !logic.isNull()) {
            if (logic == "EQ") m_logic = EqualState::EQ;
            else if (logic == "NOT_EQ") m_logic = EqualState::NOT_EQ;
            else noLogic = true;
        } else noLogic = true;

        if (noLogic) {
            ScadaLogger::write(QString("Невірний чи не існуючий тип логіки: %1").arg(m_tag));
            return false;
        }

        if (para["setPoint"].isDouble()) {
            m_setPoint = para["setPoint"].toDouble();
        } else {
            ScadaLogger::write(QString("Невірний чи не існуюча уставка: %1").arg(m_tag));
            return false;
        }

        return true;
    };

    AlarmResult handle(std::optional<double> value) override {
        static const double FLOAT_LIMIT_RANGE = 0.00001; // я знаю! в мене такої точності немає, статисячної досить
        if(m_currVal == value)  return AlarmResult::None;
        m_currVal = value;
        changeAlarmTxt();
        if(m_currVal) {
            bool isAlarm = std::fabs(*m_currVal - m_setPoint) < FLOAT_LIMIT_RANGE;
            if(m_logic == EqualState::NOT_EQ) isAlarm = !isAlarm;
            if (isAlarm != m_onAlarm) {
                m_onAlarm = isAlarm;
                if (m_onAlarm) {
                    ScadaLogger::write(QString("Аварійний стан: %1").arg(m_tag));
                    return AlarmResult::Raised;
                }
                else {
                    ScadaLogger::write(QString("Припинення аварійного стану: %1").arg(m_tag));
                    return AlarmResult::Cleared;
                }
            }
        }
        return AlarmResult::ValueChanged;
    };

    std::optional<QJsonObject> save() const override {
        QJsonObject para;
        para["tag"] = m_tag;
        para["alarmTxt"] = m_alarmTxt;
        para["type"] = "EQUAL";
        if(m_logic == EqualState::UNKNOWN) {
            ScadaLogger::write(QString("Неможливий стан при збереженні обьєкту аварії \"EQUAL\": %1").arg(m_tag));
            return std::nullopt;
        }
        para["logic"] = m_logic == EqualState::EQ ? "EQ" : "NOT_EQ";
        para["setPoint"] = m_setPoint;
        return para;
    };

private:
    double m_setPoint = 0.0;
    EqualState m_logic = EqualState::UNKNOWN;
};

