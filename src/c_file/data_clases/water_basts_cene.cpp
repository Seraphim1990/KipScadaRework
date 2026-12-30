#include "water_basts_cene.h"
#include <QResource>


WaterBastScene::WaterBastScene(QObject *parent):
    QMLDataInterfase(parent),
    m_waterPumpStatusTxt("####"),
    m_waterBastLevelText("####"),
    m_waterBastLevel(0),
    m_waterPumpStatus(std::nullopt)
{
    QResource::registerResource("Resourses/WaterBastRes.rcc");

    m_keys.insert("water_bast_level", [this](std::optional<double> value) {
        setWaterLevelProces(value);
    });

    m_keys.insert("water_pump_status", [this](std::optional<double> value) { // не охота городить ще одну функцію
        setWaterPumpStatus(static_cast<int>(*value));
    });
    m_nodes.insert(1, [this](NodeState s) {
        setConnectLost(s != NodeState::Connected);
    });
}

void WaterBastScene::initInEngine(QQmlApplicationEngine &engine)
{
    engine.rootContext()->setContextProperty("WaterBastController", this);
}

void WaterBastScene::setWaterLevelProces(std::optional<double> v)
{
    if (v) {
        setWaterBastLevel(*v);
        setWaterBastLevelText(QString("%1 м").arg(*v, 0, 'f', 2));
    } else {
        setWaterBastLevelText(QStringLiteral("####"));   // рівень не рухаємо
    }
}


double WaterBastScene::waterBastLevel() const
{
    return m_waterBastLevel ? *m_waterBastLevel : 0.0;
}

void WaterBastScene::setWaterBastLevel(double v)
{
    if (std::abs(*m_waterBastLevel - v) < 1e-4) return;
    m_waterBastLevel = v;
    emit waterBastLevelChanged();
}

QString WaterBastScene::waterBastLevelText() const
{
    return m_waterBastLevelText;
}

void WaterBastScene::setWaterBastLevelText(const QString& t)
{
    if (m_waterBastLevelText == t) return;
    m_waterBastLevelText = t;
    emit waterBastLevelTextChanged();
}

int WaterBastScene::waterPumpStatus() const
{
    return m_waterPumpStatus ? *m_waterPumpStatus : 0;
}

void WaterBastScene::setWaterPumpStatus(std::optional<double> value)
{
    if (value) {
        auto stat = static_cast<int>(*value);
        auto change = m_waterPumpStatus? m_waterPumpStatus != stat : true;
        if (change) {
            m_waterPumpStatus = stat;
            switch (*m_waterPumpStatus) {
            case 0:
                m_waterPumpStatusTxt = QString("Стоп");
                break;
            case 1:
                m_waterPumpStatusTxt = QString("Робота");
                break;
            case 2:
                m_waterPumpStatusTxt = QString("Аварія");
                break;
            default:
                m_waterPumpStatusTxt = QString("####");
                break;
            }
            emit waterPumpStatusChanged();
            emit waterPumpStatusTxtChanged();
        }
    } else if(m_waterPumpStatus) {
        m_waterPumpStatus = std::nullopt;
        m_waterPumpStatusTxt = QString("####");
        emit waterPumpStatusTxtChanged();
    }
}

void WaterBastScene::setConnectLost(bool lost)
{
    if (m_connectLost == lost) return;
    m_connectLost = lost;
    emit connectLostChanged();
}

QString WaterBastScene::waterPumpStatusTxt() const
{
    return m_waterPumpStatusTxt;
}

bool WaterBastScene::connectLost() const
{
    return m_connectLost;
}
