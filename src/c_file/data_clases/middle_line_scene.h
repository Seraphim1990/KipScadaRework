#pragma once
#include "qml_data_interfase.h"
#include <QString>

// ===== Уставки (редагуй тут) =====
namespace MiddleLimits {
constexpr double kCurrentMaxA   = 75.0;     // струм: червоний, якщо >
constexpr double kKVarMaxAbs    = 50.0;     // реактивна: червоний, якщо abs >
constexpr double kPhiMinAbs     = 0.96;     // cos φ: червоний, якщо abs <
constexpr double kVoltageMin    = 10300.0;  // напруга: червоний, якщо <
constexpr double kVoltageMax    = 10800.0;  // напруга: червоний, якщо >
}

class MiddleLineScene : public QMLDataInterfase
{
    Q_OBJECT
    // струми
    Q_PROPERTY(QString l1CurrentTxt READ l1CurrentTxt NOTIFY l1CurrentChanged FINAL)
    Q_PROPERTY(bool l1CurrentAlarm READ l1CurrentAlarm NOTIFY l1CurrentChanged FINAL)
    Q_PROPERTY(QString l2CurrentTxt READ l2CurrentTxt NOTIFY l2CurrentChanged FINAL)
    Q_PROPERTY(bool l2CurrentAlarm READ l2CurrentAlarm NOTIFY l2CurrentChanged FINAL)
    Q_PROPERTY(QString l3CurrentTxt READ l3CurrentTxt NOTIFY l3CurrentChanged FINAL)
    Q_PROPERTY(bool l3CurrentAlarm READ l3CurrentAlarm NOTIFY l3CurrentChanged FINAL)
    // напруги
    Q_PROPERTY(QString v1Txt READ v1Txt NOTIFY v1Changed FINAL)
    Q_PROPERTY(bool v1Alarm READ v1Alarm NOTIFY v1Changed FINAL)
    Q_PROPERTY(QString v2Txt READ v2Txt NOTIFY v2Changed FINAL)
    Q_PROPERTY(bool v2Alarm READ v2Alarm NOTIFY v2Changed FINAL)
    Q_PROPERTY(QString v3Txt READ v3Txt NOTIFY v3Changed FINAL)
    Q_PROPERTY(bool v3Alarm READ v3Alarm NOTIFY v3Changed FINAL)
    // потужності
    Q_PROPERTY(QString totalPowerTxt READ totalPowerTxt NOTIFY totalPowerChanged FINAL)
    Q_PROPERTY(QString totalKVarTxt READ totalKVarTxt NOTIFY totalKVarChanged FINAL)
    Q_PROPERTY(bool totalKVarAlarm READ totalKVarAlarm NOTIFY totalKVarChanged FINAL)
    Q_PROPERTY(QString totalPhiTxt READ totalPhiTxt NOTIFY totalPhiChanged FINAL)
    Q_PROPERTY(bool totalPhiAlarm READ totalPhiAlarm NOTIFY totalPhiChanged FINAL)
    // решта
    Q_PROPERTY(QString frequencyTxt READ frequencyTxt NOTIFY frequencyChanged FINAL)
    Q_PROPERTY(QString cosPhiEngineTxt READ cosPhiEngineTxt NOTIFY cosPhiEngineChanged FINAL)

    Q_PROPERTY(bool connectLost READ connectLost NOTIFY connectLostChanged FINAL)
public:
    explicit MiddleLineScene(QObject* parent = nullptr);
    void initInEngine(QQmlApplicationEngine& engine) override;

    QString l1CurrentTxt() const { return m_l1.txt; }
    bool l1CurrentAlarm() const { return m_l1.alarm; }
    QString l2CurrentTxt() const { return m_l2.txt; }
    bool l2CurrentAlarm() const { return m_l2.alarm; }
    QString l3CurrentTxt() const { return m_l3.txt; }
    bool l3CurrentAlarm() const { return m_l3.alarm; }

    QString v1Txt() const { return m_v1.txt; }
    bool v1Alarm() const { return m_v1.alarm; }
    QString v2Txt() const { return m_v2.txt; }
    bool v2Alarm() const { return m_v2.alarm; }
    QString v3Txt() const { return m_v3.txt; }
    bool v3Alarm() const { return m_v3.alarm; }

    QString totalPowerTxt() const { return m_totalPower.txt; }
    QString totalKVarTxt() const { return m_totalKVar.txt; }
    bool totalKVarAlarm() const { return m_totalKVar.alarm; }
    QString totalPhiTxt() const { return m_totalPhi.txt; }
    bool totalPhiAlarm() const { return m_totalPhi.alarm; }

    QString frequencyTxt() const { return m_frequency.txt; }
    QString cosPhiEngineTxt() const { return m_cosPhiEngine.txt; }

    bool connectLost() const;

signals:
    void l1CurrentChanged();
    void l2CurrentChanged();
    void l3CurrentChanged();
    void v1Changed();
    void v2Changed();
    void v3Changed();
    void totalPowerChanged();
    void totalKVarChanged();
    void totalPhiChanged();
    void frequencyChanged();
    void cosPhiEngineChanged();

    void connectLostChanged();

private:
    struct Reading {
        QString txt = QStringLiteral("####");
        bool alarm = false;
        bool operator==(const Reading& o) const { return txt == o.txt && alarm == o.alarm; }
    };

    // true, якщо щось змінилось (тоді треба емітити)
    static bool assign(Reading& target, const Reading& value);

    static Reading currentReading(std::optional<double> v);
    static Reading voltageReading(std::optional<double> v);
    static Reading kvarReading(std::optional<double> v);
    static Reading phiReading(std::optional<double> v);
    static Reading plainReading(std::optional<double> v, int decimals, const QString& suffix);

    Reading m_l1, m_l2, m_l3;
    Reading m_v1, m_v2, m_v3;
    Reading m_totalPower, m_totalKVar, m_totalPhi;
    Reading m_frequency, m_cosPhiEngine;

    bool m_connectLost = true;
    void setConnectLost(bool lost);
};