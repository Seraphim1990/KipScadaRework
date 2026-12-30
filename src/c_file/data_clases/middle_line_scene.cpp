#include "middle_line_scene.h"
#include <cmath>

namespace {
// Теги: якщо бекенд називає інакше, міняєш лише тут
const QString kCosPhiEngine = QStringLiteral("Cos_phi_engine_output");
const QString kL1Current    = QStringLiteral("L1_MidleCurrent");
const QString kL2Current    = QStringLiteral("L2_MidleCurrent");
const QString kL3Current    = QStringLiteral("L3_MidleCurrent");
const QString kFrequency    = QStringLiteral("MidleFrequency");
const QString kTotalPower   = QStringLiteral("TotalMiddlePower");
const QString kTotalKVar    = QStringLiteral("TotalMidleKVar");
const QString kTotalPhi     = QStringLiteral("TotalMidlePhi");
const QString kV1           = QStringLiteral("V1/V12_MidleVoltage");   // V1 / V12 ?
const QString kV2           = QStringLiteral("V2/V23_MidleVoltage");   // V2 / V23 ?
const QString kV3           = QStringLiteral("V3/V31_MidleVoltage");   // V3 / V31 ?
}

MiddleLineScene::MiddleLineScene(QObject* parent) : QMLDataInterfase(parent)
{
    m_keys.insert(kL1Current, [this](std::optional<double> v) {
        if (assign(m_l1, currentReading(v))) emit l1CurrentChanged();
    });
    m_keys.insert(kL2Current, [this](std::optional<double> v) {
        if (assign(m_l2, currentReading(v))) emit l2CurrentChanged();
    });
    m_keys.insert(kL3Current, [this](std::optional<double> v) {
        if (assign(m_l3, currentReading(v))) emit l3CurrentChanged();
    });

    m_keys.insert(kV1, [this](std::optional<double> v) {
        if (assign(m_v1, voltageReading(v))) emit v1Changed();
    });
    m_keys.insert(kV2, [this](std::optional<double> v) {
        if (assign(m_v2, voltageReading(v))) emit v2Changed();
    });
    m_keys.insert(kV3, [this](std::optional<double> v) {
        if (assign(m_v3, voltageReading(v))) emit v3Changed();
    });

    m_keys.insert(kTotalPower, [this](std::optional<double> v) {
        if (assign(m_totalPower, plainReading(v, 0, QStringLiteral(" kV")))) emit totalPowerChanged();
    });
    m_keys.insert(kTotalKVar, [this](std::optional<double> v) {
        if (assign(m_totalKVar, kvarReading(v))) emit totalKVarChanged();
    });
    m_keys.insert(kTotalPhi, [this](std::optional<double> v) {
        if (assign(m_totalPhi, phiReading(v))) emit totalPhiChanged();
    });

    m_keys.insert(kFrequency, [this](std::optional<double> v) {
        if (assign(m_frequency, plainReading(v, 2, QStringLiteral(" Hz")))) emit frequencyChanged();
    });
    m_keys.insert(kCosPhiEngine, [this](std::optional<double> v) {
        if (assign(m_cosPhiEngine, plainReading(v, 0, QString()))) emit cosPhiEngineChanged();
    });

    m_nodes.insert(3, [this](NodeState s) {
        setConnectLost(s != NodeState::Connected);
    });
}

void MiddleLineScene::initInEngine(QQmlApplicationEngine& engine)
{
    engine.rootContext()->setContextProperty("MiddleLineController", this);
}

bool MiddleLineScene::assign(Reading& target, const Reading& value)
{
    if (target == value) return false;
    target = value;
    return true;
}

MiddleLineScene::Reading MiddleLineScene::plainReading(std::optional<double> v, int decimals, const QString& suffix)
{
    if (!v) return {};
    return { QString::number(*v, 'f', decimals) + suffix, false };
}

MiddleLineScene::Reading MiddleLineScene::currentReading(std::optional<double> v)
{
    if (!v) return {};
    return { QString::number(*v, 'f', 2) + QStringLiteral(" A"),
            *v > MiddleLimits::kCurrentMaxA };
}

MiddleLineScene::Reading MiddleLineScene::voltageReading(std::optional<double> v)
{
    if (!v) return {};
    return { QString::number(qRound(*v)),
            *v < MiddleLimits::kVoltageMin || *v > MiddleLimits::kVoltageMax };
}

MiddleLineScene::Reading MiddleLineScene::kvarReading(std::optional<double> v)
{
    if (!v) return {};
    return { QString::number(*v, 'f', 0) + QStringLiteral(" kVar"),
            std::fabs(*v) > MiddleLimits::kKVarMaxAbs };
}

MiddleLineScene::Reading MiddleLineScene::phiReading(std::optional<double> v)
{
    if (!v) return {};
    return { QString::number(*v, 'f', 3) + QStringLiteral(" cos \u03C6"),
            std::fabs(*v) < MiddleLimits::kPhiMinAbs };
}
bool MiddleLineScene::connectLost() const
{
    return m_connectLost;
}

void MiddleLineScene::setConnectLost(bool lost)
{
    if (m_connectLost == lost) return;
    m_connectLost = lost;
    emit connectLostChanged();
}
