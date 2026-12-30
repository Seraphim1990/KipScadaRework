#include "compressor_scene.h"
#include <QResource>

CompressorScene::CompressorScene(QObject* parent):
    QMLDataInterfase(parent),
    m_alarmFanStatus(false),
    m_freqIceFans(0),
    m_freqIceFansTxt("####"),
    m_freqChillFans(0),
    m_freqChillFansTxt("####"),
    m_pFreonChiller(std::nullopt),
    m_currentChillerFansTxt("####"),
    m_currentChillerFans(std::nullopt),
    m_pFreonChillerTxt("####"),
    m_pFreonIce(std::nullopt),
    m_pFreonIceTxt("####"),
    m_currentIceFansTxt("####"),
    m_currentIceFans(std::nullopt),
    m_chillWaterTTxt("####"),
    m_chillWaterTColor(0,0,255),
    m_chillWaterT(std::nullopt),
    m_iceWaterT(std::nullopt),
    m_iceWaterTColor(0, 0, 255),
    m_iceWaterTTxt("####"),
    m_graberAlarm(false),
    m_endSwitchGraberAlarm(false),
    m_graberPos(0),
    m_iceCmp1State(0),
    m_iceCmp1Work(std::nullopt),
    m_iceCmp1Alarm(std::nullopt),
    m_iceCmp1StateTxt("####"),
    m_iceCmp2State(0),
    m_iceCmp2Work(std::nullopt),
    m_iceCmp2Alarm(std::nullopt),
    m_iceCmp2StateTxt("####"),
    m_chillCmp1State(0),
    m_chillCmp1Work(std::nullopt),
    m_chillCmp1Er10(std::nullopt),
    m_chillCmp1Er15(std::nullopt),
    m_chillCmp1StateTxt("####"),
    m_chillCmp2State(0),
    m_chillCmp2Work(std::nullopt),
    m_chillCmp2Er11(std::nullopt),
    m_chillCmp2Er16(std::nullopt),
    m_chillCmp2StateTxt("####")
{
    QResource::registerResource("Resourses/compressor.rcc");

    m_keys.insert("alarm_fan_status", [this](std::optional<double> v){setAlarmFanStatus(v);});
    m_keys.insert("frequency_ice_fans", [this](std::optional<double> v){setFreqIceFans(v);});
    m_keys.insert("frequency_chliller_fans", [this](std::optional<double> v){setFreqChillFans(v);});
    m_keys.insert("p_freon_chiller", [this](std::optional<double> v){setPFreonChiller(v);});
    m_keys.insert("current_chliller_fans", [this](std::optional<double> v){setCurrentChillerFans(v);});
    m_keys.insert("p_freon_ice",    [this](std::optional<double> v){setPFreonIce(v);});
    m_keys.insert("current_ice_fans", [this](std::optional<double> v){setCurrentIceFans(v);});
    m_keys.insert("t_chill_water",  [this](std::optional<double> v){setTChillWaterT(v);});
    m_keys.insert("t_ice_water",    [this](std::optional<double> v){setTIcelWaterT(v);});
    m_keys.insert("graber_alarm",   [this](std::optional<double> v){setGraberAlarm(v);});
    m_keys.insert("end_switch_alarm", [this](std::optional<double> v){setEndSwitchGraberAlarm(v);});
    m_keys.insert("graber_pos",     [this](std::optional<double> v){setGraberPos(v);});
    m_keys.insert("ice_cmp1_work",  [this](std::optional<double> v){setIceCMP1Work(v);});
    m_keys.insert("ice_cmp1_alarm", [this](std::optional<double> v){setIceCMP1Alarm(v);});
    m_keys.insert("ice_cmp2_work",  [this](std::optional<double> v){setIceCMP2Work(v);});
    m_keys.insert("ice_cmp2_alarm", [this](std::optional<double> v){setIceCMP2Alarm(v);});
    m_keys.insert("chil_cmp1_work", [this](std::optional<double> v){ setChillCMP1Work(v); });
    m_keys.insert("chiller_Er10",   [this](std::optional<double> v){ setChillCMP1Er10(v); });
    m_keys.insert("chiller_Er15",   [this](std::optional<double> v){ setChillCMP1Er15(v); });
    m_keys.insert("chil_cmp2_work", [this](std::optional<double> v){ setChillCMP2Work(v); });
    m_keys.insert("chiller_Er11",   [this](std::optional<double> v){ setChillCMP2Er11(v); });
    m_keys.insert("chiller_Er16",   [this](std::optional<double> v){ setChillCMP2Er16(v); });
    for (std::size_t i = 0; i < m_icePlateHot.size(); ++i) {
        m_keys.insert(QStringLiteral("ice_plate%1_is_hot").arg(i + 1),
                      [this, i](std::optional<double> v) { setIcePlateHot(i, v); });
    }
    m_nodes.insert(1, [this](NodeState s) {
        setConnectLost(s != NodeState::Connected);
    });
}

void CompressorScene::initInEngine(QQmlApplicationEngine &engine)
{
    engine.rootContext()->setContextProperty("CompressorSceneController", this);
}

bool CompressorScene::alarmFanStatus() const
{
    return m_alarmFanStatus;
}

void CompressorScene::setAlarmFanStatus(std::optional<double> newStat) // тут буде приходити 0.0 або 1.0, API видеє F64, плата за універсальність
{
    if(!newStat) return;
    if (auto stat = static_cast<bool>(*newStat); stat != m_alarmFanStatus) {
        m_alarmFanStatus = stat;
        emit alarmFanStatusChanged();
    }
}

void CompressorScene::setFreqIceFans(std::optional<double> newStat)
{
    if(newStat) {
        if(auto stat = static_cast<int>(*newStat); stat != m_freqIceFans) {
            m_freqIceFans = stat;
            emit freqIceFansChanged();
            m_freqIceFansTxt = QString("%1 Hz").arg(*newStat, 0, 'f', 1);
            emit freqIceFansTxtChanged();
        }
    } else if (m_freqIceFansTxt != "####") {
        m_freqIceFansTxt = QString("####");
        emit freqIceFansTxtChanged();
    }
}

void CompressorScene::setFreqChillFans(std::optional<double> newStat)
{
    if(newStat) {
        if(auto stat = static_cast<int>(*newStat); stat != m_freqChillFans) {
            m_freqChillFans = stat;
            emit freqChillFansChanged();
            m_freqChillFansTxt = QString("%1 Hz").arg(*newStat, 0, 'f', 1);
            emit freqChillFansTxtChanged();
        }
    } else if (m_freqChillFansTxt != "####") {
        m_freqChillFansTxt = QString("####");
        emit freqChillFansTxtChanged();
    }
}

void CompressorScene::setPFreonChiller(std::optional<double> newStat)
{
    if(newStat) {
        double stat = static_cast<double>(*newStat)/2.66072506;
        bool go_ahead = m_pFreonChiller ? std::fabs(*m_pFreonChiller - stat) > 0.1 : true;
        if(go_ahead) {
            m_pFreonChiller = stat;
            m_pFreonChillerTxt = QString("%1 kPa").arg(*m_pFreonChiller, 0, 'f', 1);
            emit pFreonChillerTxtChanged();
        }
    } else if (m_pFreonChiller) {
        m_pFreonChiller = std::nullopt;
        m_pFreonChillerTxt = QString("####");
        emit pFreonChillerTxtChanged();
    }
}

void CompressorScene::setCurrentChillerFans(std::optional<double> newStat)
{
    if(newStat) {
        bool go_ahead = m_currentChillerFans ? std::fabs(*m_currentChillerFans - *newStat) > 0.1 : true;
        if(go_ahead) {
            m_currentChillerFans = *newStat;
            m_currentChillerFansTxt = QString("%1 A").arg(*m_currentChillerFans, 0, 'f', 1);
            emit currentChillerFansTxtChanged();
        }
    } else if (m_currentChillerFans) {
        m_currentChillerFans = std::nullopt;
        m_currentChillerFansTxt = QString("####");
        emit currentChillerFansTxtChanged();
    }
}

void CompressorScene::setPFreonIce(std::optional<double> newStat)
{
    if(newStat) {
        bool go_ahead = m_pFreonIce ? std::fabs(*m_pFreonIce - *newStat) > 0.1 : true;
        if (go_ahead) {
            m_pFreonIce = newStat;
            m_pFreonIceTxt = QString("%1 kPa").arg(*m_pFreonIce, 0, 'f', 1);
            emit pFreonIceTxtChanged();
        }
    } else if (m_pFreonIce) {
        m_pFreonIce = std::nullopt;
        m_pFreonIceTxt = QString("####");
        emit pFreonIceTxtChanged();
    }
}

void CompressorScene::setCurrentIceFans(std::optional<double> newStat)
{
    if(newStat) {
        bool go_ahead = m_currentIceFans ? std::fabs(*m_currentIceFans - *newStat) > 0.1 : true;
        if (go_ahead) {
            m_currentIceFans = newStat;
            m_currentIceFansTxt = QString("%1 A").arg(*m_currentIceFans, 0, 'f', 1);
            emit currentIceFansTxtChanged();
        }

    } else if (m_currentIceFans) {
        m_currentIceFans = std::nullopt;
        m_currentIceFansTxt = QString("####");
        emit currentIceFansTxtChanged();
    }
}

void CompressorScene::setTChillWaterT(std::optional<double> newStat)
{
    if(newStat) {
        bool go_ahead = m_chillWaterT ? std::fabs(*m_chillWaterT - *newStat) > 0.1 : true;
        if(go_ahead) {
            m_chillWaterT = newStat;
            m_chillWaterTTxt = QString("%1 °C").arg(*m_chillWaterT, 0, 'f', 1);

            int red = *m_chillWaterT < 0 ? 0 : (*m_chillWaterT > 5 ? 255 : (*m_chillWaterT / 5) * 255);
            int green = 0;
            int blue = 255 - red;
            m_chillWaterTColor = QColor(red, green, blue);

            emit chillWaterTColorChanged();
            emit chillWaterTTxtChanged();
        }
    } else if (m_chillWaterT) {
        m_chillWaterT = std::nullopt;
        m_chillWaterTTxt = QString("####");
        emit chillWaterTTxtChanged();
    }
}

void CompressorScene::setTIcelWaterT(std::optional<double> newStat)
{
    if(newStat) {
        bool go_ahead = m_iceWaterT ? std::fabs(*m_iceWaterT - *newStat) > 0.1 : true;
        if(go_ahead) {
            m_iceWaterT = newStat;
            m_iceWaterTTxt = QString("%1 °C").arg(*m_iceWaterT, 0, 'f', 1);

            int red = *m_iceWaterT < 0 ? 0 : (*m_iceWaterT > 5 ? 255 : (*m_iceWaterT / 5) * 255);
            int green = 0;
            int blue = 255 - red;
            m_iceWaterTColor = QColor(red, green, blue);

            emit iceWaterTTxtChanged();
            emit iceWaterTColorChanged();
        }
    } else if(m_iceWaterT) {
        m_iceWaterT = std::nullopt;
        m_iceWaterTTxt = QString("####");
        emit iceWaterTTxtChanged();
    }
}

void CompressorScene::setGraberAlarm(std::optional<double> newStat)
{
    if (newStat) {
        if (auto stat = static_cast<bool>(*newStat); stat != m_graberAlarm) {
            m_graberAlarm = stat;
            emit graberAlarmChanged();
        }
    }
}

void CompressorScene::setEndSwitchGraberAlarm(std::optional<double> newStat)
{
    if (newStat) {
        if (auto stat = static_cast<bool>(*newStat); stat != m_endSwitchGraberAlarm) {
            m_endSwitchGraberAlarm = stat;
            emit endSwitchGraberAlarmChanged();
        }
    }
}

void CompressorScene::setGraberPos(std::optional<double> newStat)
{
    if (newStat) {
        if (auto stat = static_cast<int>(*newStat); stat != m_graberPos) {
            m_graberPos = stat;
            emit graberPosChanged();
        }
    }
}

void CompressorScene::setIceCMP1Work(std::optional<double> v)
{
    m_iceCmp1Work = v ? std::optional<bool>(*v != 0.0) : std::nullopt;
    recalcIceCmp1();
}

void CompressorScene::setIceCMP1Alarm(std::optional<double> v)
{
    m_iceCmp1Alarm = v ? std::optional<bool>(*v != 0.0) : std::nullopt;
    recalcIceCmp1();
}

void CompressorScene::recalcIceCmp1()
{
    int code = 0;
    QString txt;
    if (m_iceCmp1Alarm && *m_iceCmp1Alarm) { code = 2;  txt = "Аварія"; }
    else if (!m_iceCmp1Work || !m_iceCmp1Alarm) { txt = "####"; }
    else if (*m_iceCmp1Work) { code = 1;  txt = "Робота"; }
    else                     { code = 0;  txt = "Стоп"; }

    if (code != m_iceCmp1State) { m_iceCmp1State = code; emit iceCmp1StateChanged(); }
    if (txt != m_iceCmp1StateTxt) { m_iceCmp1StateTxt = txt; emit iceCmp1StateTxtChanged(); }
}

void CompressorScene::setIceCMP2Work(std::optional<double> v)
{
    m_iceCmp2Work = v ? std::optional<bool>(*v != 0.0) : std::nullopt;
    recalcIceCmp2();
}

void CompressorScene::setIceCMP2Alarm(std::optional<double> v)
{
    m_iceCmp2Alarm = v ? std::optional<bool>(*v != 0.0) : std::nullopt;
    recalcIceCmp2();
}

void CompressorScene::recalcIceCmp2()
{
    int code = 0;
    QString txt;
    if (m_iceCmp2Alarm && *m_iceCmp2Alarm) { code = 2;  txt = "Аварія"; }
    else if (!m_iceCmp2Work || !m_iceCmp2Alarm) { txt = "####"; }
    else if (*m_iceCmp2Work) { code = 1;  txt = "Робота"; }
    else                     { code = 0;  txt = "Стоп"; }

    if (code != m_iceCmp2State) { m_iceCmp2State = code; emit iceCmp2StateChanged(); }
    if (txt != m_iceCmp2StateTxt) { m_iceCmp2StateTxt = txt; emit iceCmp2StateTxtChanged(); }
}
void CompressorScene::setChillCMP1Work(std::optional<double> v)
{
    m_chillCmp1Work = v ? std::optional<bool>(*v != 0.0) : std::nullopt;
    recalcChillCmp1();
}
void CompressorScene::setChillCMP1Er10(std::optional<double> v)
{
    m_chillCmp1Er10 = v ? std::optional<bool>(*v != 0.0) : std::nullopt;
    recalcChillCmp1();
}
void CompressorScene::setChillCMP1Er15(std::optional<double> v)
{
    m_chillCmp1Er15 = v ? std::optional<bool>(*v != 0.0) : std::nullopt;
    recalcChillCmp1();
}

void CompressorScene::recalcChillCmp1()
{
    int code = 0;
    QString txt = "####";
    const bool anyAlarm = (m_chillCmp1Er10 && *m_chillCmp1Er10) || (m_chillCmp1Er15 && *m_chillCmp1Er15);
    if (anyAlarm) { code = 2; txt = "Аварія"; }
    else if (m_chillCmp1Work && m_chillCmp1Er10 && m_chillCmp1Er15) {
        code = *m_chillCmp1Work ? 1 : 0;
        txt = *m_chillCmp1Work ? "Робота" : "Стоп";
    }

    if (code != m_chillCmp1State) { m_chillCmp1State = code; emit chillCmp1StateChanged(); }
    if (txt != m_chillCmp1StateTxt) { m_chillCmp1StateTxt = txt; emit chillCmp1StateTxtChanged(); }
}

void CompressorScene::setChillCMP2Work(std::optional<double> v)
{
    m_chillCmp2Work = v ? std::optional<bool>(*v != 0.0) : std::nullopt;
    recalcChillCmp2();
}
void CompressorScene::setChillCMP2Er11(std::optional<double> v)
{
    m_chillCmp2Er11 = v ? std::optional<bool>(*v != 0.0) : std::nullopt;
    recalcChillCmp1();
}
void CompressorScene::setChillCMP2Er16(std::optional<double> v)
{
    m_chillCmp2Er16 = v ? std::optional<bool>(*v != 0.0) : std::nullopt;
    recalcChillCmp1();
}

void CompressorScene::recalcChillCmp2()
{
    int code = 0;
    QString txt = "####";
    const bool anyAlarm = (m_chillCmp2Er11 && *m_chillCmp2Er11) || (m_chillCmp2Er16 && *m_chillCmp2Er16);
    if (anyAlarm) { code = 2; txt = "Аварія"; }
    else if (m_chillCmp2Work && m_chillCmp2Er11 && m_chillCmp2Er16) {
        code = *m_chillCmp2Work ? 1 : 0;
        txt = *m_chillCmp2Work ? "Робота" : "Стоп";
    }

    if (code != m_chillCmp2State) { m_chillCmp2State = code; emit chillCmp2StateChanged(); }
    if (txt != m_chillCmp2StateTxt) { m_chillCmp2StateTxt = txt; emit chillCmp2StateTxtChanged(); }
}

void CompressorScene::setIcePlateHot(std::size_t i, std::optional<double> v)
{
    if (!v) return;   // nullopt ігноруємо

    static constexpr void (CompressorScene::*kSignals[5])() = {
        &CompressorScene::icePlate1HotChanged,
        &CompressorScene::icePlate2HotChanged,
        &CompressorScene::icePlate3HotChanged,
        &CompressorScene::icePlate4HotChanged,
        &CompressorScene::icePlate5HotChanged,
    };

    const bool hot = *v != 0.0;
    if (m_icePlateHot[i] == hot) return;
    m_icePlateHot[i] = hot;
    emit (this->*kSignals[i])();
}

int CompressorScene::freqIceFans() const
{
    return m_freqIceFans;
}

QString CompressorScene::freqIceFansTxt() const
{
    return m_freqIceFansTxt;
}


int CompressorScene::freqChillFans() const
{
    return m_freqChillFans;
}

QString CompressorScene::freqChillFansTxt() const
{
    return m_freqChillFansTxt;
}

QString CompressorScene::pFreonChillerTxt() const
{
    return m_pFreonChillerTxt;
}


QString CompressorScene::currentChillerFansTxt() const
{
    return m_currentChillerFansTxt;
}


QString CompressorScene::pFreonIceTxt() const
{
    return m_pFreonIceTxt;
}


QString CompressorScene::currentIceFansTxt() const
{
    return m_currentIceFansTxt;
}

QString CompressorScene::chillWaterTTxt() const
{
    return m_chillWaterTTxt;
}

QColor CompressorScene::chillWaterTColor() const
{
    return m_chillWaterTColor;
}


QString CompressorScene::iceWaterTTxt() const
{
    return m_iceWaterTTxt;
}

QColor CompressorScene::iceWaterTColor() const
{
    return m_iceWaterTColor;
}

bool CompressorScene::graberAlarm() const
{
    return m_graberAlarm;
}

bool CompressorScene::endSwitchGraberAlarm() const
{
    return m_endSwitchGraberAlarm;
}

int CompressorScene::graberPos() const
{
    return m_graberPos;
}


int CompressorScene::iceCmp1State() const
{
    return m_iceCmp1State;
}

QString CompressorScene::iceCmp1StateTxt() const
{
    return m_iceCmp1StateTxt;
}

int CompressorScene::iceCmp2State() const
{
    return m_iceCmp2State;
}

QString CompressorScene::iceCmp2StateTxt() const
{
    return m_iceCmp2StateTxt;
}

bool CompressorScene::connectLost() const
{
    return m_connectLost;
}

void CompressorScene::setConnectLost(bool lost)
{
    if (m_connectLost == lost) return;
    m_connectLost = lost;
    emit connectLostChanged();
}