#include "basement_scene.h"

#include <QResource>


BasementScene::BasementScene(QObject* parent) : QMLDataInterfase(parent)
{
    QResource::registerResource("Resourses/Pd_res.rcc");
    bindInt("after_osmos_pump_1_btn",  m_afterOsmos1Btn,     &BasementScene::afterOsmos1BtnChanged);
    bindFlag("after_osmos_pump_1_freq", m_afterOsmos1Running, &BasementScene::afterOsmos1RunningChanged, true);
    bindPress("after_osmos_pump_1_press", m_afterOsmos1PressTxt, &BasementScene::afterOsmos1PressTxtChanged);
    bindInt("after_osmos_pump_2_btn",  m_afterOsmos2Btn,     &BasementScene::afterOsmos2BtnChanged);
    bindFlag("after_osmos_pump_2_freq", m_afterOsmos2Running, &BasementScene::afterOsmos2RunningChanged, true);

    bindInt("osmos_pump_1_btn",  m_osmos1Btn,     &BasementScene::osmos1BtnChanged);
    bindFlag("osmos_pump_1_freq", m_osmos1Running, &BasementScene::osmos1RunningChanged, true);
    bindPress("osmos_pump_1_press", m_osmos1PressTxt, &BasementScene::osmos1PressTxtChanged);
    bindInt("osmos_pump_2_btn",  m_osmos2Btn,     &BasementScene::osmos2BtnChanged);
    bindFlag("osmos_pump_2_freq", m_osmos2Running, &BasementScene::osmos2RunningChanged, true);

    bindLevel("dirty_water_level", m_dirtyWaterLevel, m_dirtyWaterLevelTxt,
              &BasementScene::dirtyWaterLevelChanged, &BasementScene::dirtyWaterLevelTxtChanged);
    bindLevel("osmos_water_level", m_osmosWaterLevel, m_osmosWaterLevelTxt,
              &BasementScene::osmosWaterLevelChanged, &BasementScene::osmosWaterLevelTxtChanged);

    // nullopt -> 0 (як у QML)
    m_keys.insert("osmos_status", [this](std::optional<double> v) {
        const int s = v ? static_cast<int>(*v) : 0;
        if (s == m_osmosStatus) return;
        m_osmosStatus = s;
        emit osmosStatusChanged();
    });

    m_nodes.insert(2, [this](NodeState s) {
        setConnectLost(s != NodeState::Connected);
    });

}

void BasementScene::initInEngine(QQmlApplicationEngine& engine)
{
    engine.rootContext()->setContextProperty("BasementSceneController", this);
}

// bool: nullopt ігноруємо
void BasementScene::bindFlag(const QString& tag, bool& field, Sig sig, bool greaterThanZero)
{
    m_keys.insert(tag, [this, f = &field, sig, greaterThanZero](std::optional<double> v) {
        if (!v) return;
        const bool nv = greaterThanZero ? *v > 0.0 : *v != 0.0;
        if (*f == nv) return;
        *f = nv;
        emit (this->*sig)();
    });
}

// текст тиску: nullopt -> "####"
void BasementScene::bindPress(const QString& tag, QString& txt, Sig sig)
{
    m_keys.insert(tag, [this, t = &txt, sig](std::optional<double> v) {
        const QString nt = v ? QStringLiteral("%1 bar").arg(*v, 0, 'f', 1)
                             : QStringLiteral("####");
        if (*t == nt) return;
        *t = nt;
        emit (this->*sig)();
    });
}

// рівень: int при nullopt ігноруємо, текст -> "####"
void BasementScene::bindLevel(const QString& tag, double& level, QString& txt, Sig levelSig, Sig txtSig)
{
    m_keys.insert(tag, [this, l = &level, t = &txt, levelSig, txtSig](std::optional<double> v) {
        if (v) {
            const double nl = *v;
            if (std::fabs(*l - nl) > 0.01) { *l = nl; emit (this->*levelSig)(); }
        }
        const QString nt = v ? QStringLiteral("%1 м").arg(*v, 0, 'f', 2)
                             : QStringLiteral("####");
        if (*t != nt) { *t = nt; emit (this->*txtSig)(); }
    });
}

void BasementScene::bindInt(const QString &tag, int &field, Sig sig)
{
    m_keys.insert(tag, [this, f = &field, sig](std::optional<double> v) {
        if (!v) return;
        const int nv = static_cast<int>(*v);
        if (*f == nv) return;
        *f = nv;
        emit (this->*sig)();
    });
}
bool BasementScene::connectLost() const
{
    return m_connectLost;
}

void BasementScene::setConnectLost(bool lost)
{
    if (m_connectLost == lost) return;
    m_connectLost = lost;
    emit connectLostChanged();
}
