#pragma once
#include "qml_data_interfase.h"

#include <QColor>

class CompressorScene: public QMLDataInterfase
{
    Q_OBJECT
    Q_PROPERTY(bool alarmFanStatus READ alarmFanStatus NOTIFY alarmFanStatusChanged FINAL)
    Q_PROPERTY(int freqIceFans READ freqIceFans NOTIFY freqIceFansChanged FINAL)
    Q_PROPERTY(QString freqIceFansTxt READ freqIceFansTxt NOTIFY freqIceFansTxtChanged FINAL)
    Q_PROPERTY(QString pFreonIceTxt READ pFreonIceTxt NOTIFY pFreonIceTxtChanged FINAL)
    Q_PROPERTY(QString currentIceFansTxt READ currentIceFansTxt NOTIFY currentIceFansTxtChanged FINAL)

    Q_PROPERTY(int freqChillFans READ freqChillFans NOTIFY freqChillFansChanged FINAL)
    Q_PROPERTY(QString freqChillFansTxt READ freqChillFansTxt NOTIFY freqChillFansTxtChanged FINAL)
    Q_PROPERTY(QString pFreonChillerTxt READ pFreonChillerTxt  NOTIFY pFreonChillerTxtChanged FINAL)
    Q_PROPERTY(QString currentChillerFansTxt READ currentChillerFansTxt NOTIFY currentChillerFansTxtChanged FINAL)

    Q_PROPERTY(QString chillWaterTTxt READ chillWaterTTxt NOTIFY chillWaterTTxtChanged FINAL)
    Q_PROPERTY(QColor chillWaterTColor READ chillWaterTColor NOTIFY chillWaterTColorChanged FINAL)

    Q_PROPERTY(QString iceWaterTTxt READ iceWaterTTxt NOTIFY iceWaterTTxtChanged FINAL)
    Q_PROPERTY(QColor iceWaterTColor READ iceWaterTColor NOTIFY iceWaterTColorChanged FINAL)

    Q_PROPERTY(bool graberAlarm READ graberAlarm NOTIFY graberAlarmChanged FINAL)
    Q_PROPERTY(bool endSwitchGraberAlarm READ endSwitchGraberAlarm NOTIFY endSwitchGraberAlarmChanged FINAL)
    Q_PROPERTY(int graberPos READ graberPos NOTIFY graberPosChanged FINAL)

    Q_PROPERTY(int iceCmp1State READ iceCmp1State NOTIFY iceCmp1StateChanged FINAL)
    Q_PROPERTY(QString iceCmp1StateTxt READ iceCmp1StateTxt NOTIFY iceCmp1StateTxtChanged FINAL)
    Q_PROPERTY(int iceCmp2State READ iceCmp2State NOTIFY iceCmp2StateChanged FINAL)
    Q_PROPERTY(QString iceCmp2StateTxt READ iceCmp2StateTxt NOTIFY iceCmp2StateTxtChanged FINAL)

    Q_PROPERTY(int chillCmp1State READ chillCmp1State NOTIFY chillCmp1StateChanged FINAL)
    Q_PROPERTY(QString chillCmp1StateTxt READ chillCmp1StateTxt NOTIFY chillCmp1StateTxtChanged FINAL)
    Q_PROPERTY(int chillCmp2State READ chillCmp2State NOTIFY chillCmp2StateChanged FINAL)
    Q_PROPERTY(QString chillCmp2StateTxt READ chillCmp2StateTxt NOTIFY chillCmp2StateTxtChanged FINAL)

    Q_PROPERTY(bool icePlate1Hot READ icePlate1Hot NOTIFY icePlate1HotChanged FINAL)
    Q_PROPERTY(bool icePlate2Hot READ icePlate2Hot NOTIFY icePlate2HotChanged FINAL)
    Q_PROPERTY(bool icePlate3Hot READ icePlate3Hot NOTIFY icePlate3HotChanged FINAL)
    Q_PROPERTY(bool icePlate4Hot READ icePlate4Hot NOTIFY icePlate4HotChanged FINAL)
    Q_PROPERTY(bool icePlate5Hot READ icePlate5Hot NOTIFY icePlate5HotChanged FINAL)

    Q_PROPERTY(bool connectLost READ connectLost NOTIFY connectLostChanged FINAL)

public:
    CompressorScene(QObject* parent = nullptr);
    void initInEngine(QQmlApplicationEngine &engine) override;

    bool alarmFanStatus() const;

    int freqIceFans() const;

    QString freqIceFansTxt() const;

    int freqChillFans() const;
    QString freqChillFansTxt() const;

    QString pFreonChillerTxt() const;

    QString currentChillerFansTxt() const;

    QString pFreonIceTxt() const;

    QString currentIceFansTxt() const;

    QString chillWaterTTxt() const;

    QColor chillWaterTColor() const;

    QString iceWaterTTxt() const;

    QColor iceWaterTColor() const;

    bool graberAlarm() const;

    bool endSwitchGraberAlarm() const;

    int graberPos() const;

    int iceCmp1State() const;
    QString iceCmp1StateTxt() const;
    int iceCmp2State() const;
    QString iceCmp2StateTxt() const;

    int chillCmp1State() const { return m_chillCmp1State; }
    QString chillCmp1StateTxt() const { return m_chillCmp1StateTxt; }
    int chillCmp2State() const { return m_chillCmp2State; }
    QString chillCmp2StateTxt() const { return m_chillCmp2StateTxt; }

    bool icePlate1Hot() const { return m_icePlateHot[0]; }
    bool icePlate2Hot() const { return m_icePlateHot[1]; }
    bool icePlate3Hot() const { return m_icePlateHot[2]; }
    bool icePlate4Hot() const { return m_icePlateHot[3]; }
    bool icePlate5Hot() const { return m_icePlateHot[4]; }

    bool connectLost() const;

signals:
    void alarmFanStatusChanged();

    void freqIceFansChanged();
    void freqIceFansTxtChanged();
    void pFreonIceTxtChanged();

    void freqChillFansChanged();
    void freqChillFansTxtChanged();
    void pFreonChillerTxtChanged();
    void currentChillerFansTxtChanged();

    void currentIceFansTxtChanged();

    void chillWaterTTxtChanged();
    void chillWaterTColorChanged();

    void iceWaterTTxtChanged();
    void iceWaterTColorChanged();

    void graberAlarmChanged();
    void endSwitchGraberAlarmChanged();
    void graberPosChanged();

    void iceCmp1StateChanged();
    void iceCmp1StateTxtChanged();
    void iceCmp2StateChanged();
    void iceCmp2StateTxtChanged();

    void chillCmp1StateChanged();
    void chillCmp1StateTxtChanged();
    void chillCmp2StateChanged();
    void chillCmp2StateTxtChanged();

    void icePlate1HotChanged();
    void icePlate2HotChanged();
    void icePlate3HotChanged();
    void icePlate4HotChanged();
    void icePlate5HotChanged();

    void connectLostChanged();

private:

    bool m_alarmFanStatus;
    void setAlarmFanStatus(std::optional<double> newStat);

    int m_freqIceFans;
    QString m_freqIceFansTxt;
    void setFreqIceFans(std::optional<double> newStat);

    int m_freqChillFans;
    QString m_freqChillFansTxt;
    void setFreqChillFans(std::optional<double> newStat);

    std::optional<double> m_pFreonChiller;
    QString m_pFreonChillerTxt;
    void setPFreonChiller(std::optional<double> newStat);

    QString m_currentChillerFansTxt;
    std::optional<double> m_currentChillerFans;
    void setCurrentChillerFans(std::optional<double> newStat);


    QString m_pFreonIceTxt;
    std::optional<double> m_pFreonIce;
    void setPFreonIce(std::optional<double> newStat);

    QString m_currentIceFansTxt;
    std::optional<double> m_currentIceFans;
    void setCurrentIceFans(std::optional<double> newStat);

    QString m_chillWaterTTxt;
    QColor m_chillWaterTColor;
    std::optional<double> m_chillWaterT;
    void setTChillWaterT(std::optional<double> newStat);

    QString m_iceWaterTTxt;
    QColor m_iceWaterTColor;
    std::optional<double> m_iceWaterT;
    void setTIcelWaterT(std::optional<double> newStat);

    bool m_graberAlarm;
    void setGraberAlarm(std::optional<double> newStat);

    bool m_endSwitchGraberAlarm;
    void setEndSwitchGraberAlarm(std::optional<double> newStat);

    int m_graberPos;
    void setGraberPos(std::optional<double> newStat);

    int m_iceCmp1State;
    std::optional<bool> m_iceCmp1Work;
    std::optional<bool> m_iceCmp1Alarm;
    QString m_iceCmp1StateTxt;
    void setIceCMP1Work(std::optional<double> newStat);
    void setIceCMP1Alarm(std::optional<double> newStat);
    void recalcIceCmp1();

    int m_iceCmp2State;
    std::optional<bool> m_iceCmp2Work;
    std::optional<bool> m_iceCmp2Alarm;
    QString m_iceCmp2StateTxt;
    void setIceCMP2Work(std::optional<double> newStat);
    void setIceCMP2Alarm(std::optional<double> newStat);
    void recalcIceCmp2();

    int m_chillCmp1State;
    std::optional<bool> m_chillCmp1Work;
    std::optional<bool> m_chillCmp1Er10;
    std::optional<bool> m_chillCmp1Er15;
    QString m_chillCmp1StateTxt;
    void setChillCMP1Work(std::optional<double> v);
    void setChillCMP1Er10(std::optional<double> v);
    void setChillCMP1Er15(std::optional<double> v);
    void recalcChillCmp1();

    int m_chillCmp2State;
    std::optional<bool> m_chillCmp2Work;
    std::optional<bool> m_chillCmp2Er11;
    std::optional<bool> m_chillCmp2Er16;
    QString m_chillCmp2StateTxt;
    void setChillCMP2Work(std::optional<double> v);
    void setChillCMP2Er11(std::optional<double> v);
    void setChillCMP2Er16(std::optional<double> v);
    void recalcChillCmp2();

    std::array<bool, 5> m_icePlateHot{};   // усі false на старті
    void setIcePlateHot(std::size_t i, std::optional<double> v);

    bool m_connectLost = true;
    void setConnectLost(bool lost);
};

