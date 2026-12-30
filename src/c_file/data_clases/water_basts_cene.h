#pragma once
#include "qml_data_interfase.h"

class WaterBastScene: public QMLDataInterfase
{
    Q_OBJECT
    Q_PROPERTY(double waterBastLevel READ waterBastLevel NOTIFY waterBastLevelChanged FINAL)
    Q_PROPERTY(QString waterBastLevelText READ waterBastLevelText NOTIFY waterBastLevelTextChanged FINAL)
    Q_PROPERTY(int waterPumpStatus READ waterPumpStatus NOTIFY waterPumpStatusChanged FINAL)
    Q_PROPERTY(QString waterPumpStatusTxt READ waterPumpStatusTxt NOTIFY waterPumpStatusTxtChanged FINAL)

    Q_PROPERTY(bool connectLost READ connectLost NOTIFY connectLostChanged FINAL)
public:
    WaterBastScene(QObject* parent = nullptr);

    void initInEngine(QQmlApplicationEngine &engine) override;

    double waterBastLevel() const;
    void setWaterBastLevel(double newWaterBastLevel);

    QString waterBastLevelText() const;
    void setWaterBastLevelText(const QString &newWaterBastLevelText);

    int waterPumpStatus() const;
    QString waterPumpStatusTxt() const;

    bool connectLost() const;

signals:
    void waterBastLevelChanged();
    void waterBastLevelTextChanged();

    void waterPumpStatusChanged();
    void waterPumpStatusTxtChanged();

    void connectLostChanged();

private:
    std::optional<double> m_waterBastLevel;
    QString m_waterBastLevelText;
    std::optional<int> m_waterPumpStatus;
    void setWaterLevelProces(std::optional<double> newValue);
    QString m_waterPumpStatusTxt;
    void setWaterPumpStatus(std::optional<double> value);

    bool m_connectLost = true;
    void setConnectLost(bool lost);
};

