#pragma once

#include "qml_data_interfase.h"

class BasementScene: public QMLDataInterfase
{
    Q_OBJECT

    Q_PROPERTY(int afterOsmos1Btn READ afterOsmos1Btn NOTIFY afterOsmos1BtnChanged FINAL)
    Q_PROPERTY(bool afterOsmos1Running READ afterOsmos1Running NOTIFY afterOsmos1RunningChanged FINAL)
    Q_PROPERTY(QString afterOsmos1PressTxt READ afterOsmos1PressTxt NOTIFY afterOsmos1PressTxtChanged FINAL)
    Q_PROPERTY(int afterOsmos2Btn READ afterOsmos2Btn NOTIFY afterOsmos2BtnChanged FINAL)
    Q_PROPERTY(bool afterOsmos2Running READ afterOsmos2Running NOTIFY afterOsmos2RunningChanged FINAL)

    Q_PROPERTY(int osmos1Btn READ osmos1Btn NOTIFY osmos1BtnChanged FINAL)
    Q_PROPERTY(bool osmos1Running READ osmos1Running NOTIFY osmos1RunningChanged FINAL)
    Q_PROPERTY(QString osmos1PressTxt READ osmos1PressTxt NOTIFY osmos1PressTxtChanged FINAL)
    Q_PROPERTY(int osmos2Btn READ osmos2Btn NOTIFY osmos2BtnChanged FINAL)
    Q_PROPERTY(bool osmos2Running READ osmos2Running NOTIFY osmos2RunningChanged FINAL)

    // рівні
    Q_PROPERTY(double dirtyWaterLevel READ dirtyWaterLevel NOTIFY dirtyWaterLevelChanged FINAL)
    Q_PROPERTY(QString dirtyWaterLevelTxt READ dirtyWaterLevelTxt NOTIFY dirtyWaterLevelTxtChanged FINAL)
    Q_PROPERTY(double osmosWaterLevel READ osmosWaterLevel NOTIFY osmosWaterLevelChanged FINAL)
    Q_PROPERTY(QString osmosWaterLevelTxt READ osmosWaterLevelTxt NOTIFY osmosWaterLevelTxtChanged FINAL)

    Q_PROPERTY(int osmosStatus READ osmosStatus NOTIFY osmosStatusChanged FINAL)

    Q_PROPERTY(bool connectLost READ connectLost NOTIFY connectLostChanged FINAL)
public:
    BasementScene(QObject* parent = nullptr);

    void initInEngine(QQmlApplicationEngine &engine) override;
    int afterOsmos1Btn() const { return m_afterOsmos1Btn; }
    bool afterOsmos1Running() const { return m_afterOsmos1Running; }
    QString afterOsmos1PressTxt() const { return m_afterOsmos1PressTxt; }
    int afterOsmos2Btn() const { return m_afterOsmos2Btn; }
    bool afterOsmos2Running() const { return m_afterOsmos2Running; }

    int osmos1Btn() const { return m_osmos1Btn; }
    bool osmos1Running() const { return m_osmos1Running; }
    QString osmos1PressTxt() const { return m_osmos1PressTxt; }
    int osmos2Btn() const { return m_osmos2Btn; }
    bool osmos2Running() const { return m_osmos2Running; }

    double dirtyWaterLevel() const { return m_dirtyWaterLevel; }
    QString dirtyWaterLevelTxt() const { return m_dirtyWaterLevelTxt; }
    double osmosWaterLevel() const { return m_osmosWaterLevel; }
    QString osmosWaterLevelTxt() const { return m_osmosWaterLevelTxt; }
    int osmosStatus() const { return m_osmosStatus; }

    bool connectLost() const;

signals:
    void afterOsmos1BtnChanged();
    void afterOsmos1RunningChanged();
    void afterOsmos1PressTxtChanged();
    void afterOsmos2BtnChanged();
    void afterOsmos2RunningChanged();
    void osmos1BtnChanged();
    void osmos1RunningChanged();
    void osmos1PressTxtChanged();
    void osmos2BtnChanged();
    void osmos2RunningChanged();
    void dirtyWaterLevelChanged();
    void dirtyWaterLevelTxtChanged();
    void osmosWaterLevelChanged();
    void osmosWaterLevelTxtChanged();
    void osmosStatusChanged();


    void connectLostChanged();

private:
    using Sig = void (BasementScene::*)();

    // хелпери реєстрації
    void bindFlag(const QString& tag, bool& field, Sig sig, bool greaterThanZero);
    void bindPress(const QString& tag, QString& txt, Sig sig);
    void bindLevel(const QString& tag, double& level, QString& txt, Sig levelSig, Sig txtSig);
    void bindInt(const QString& tag, int& field, Sig sig);

    int m_afterOsmos1Btn = 0;
    bool m_afterOsmos1Running = false;
    QString m_afterOsmos1PressTxt = QStringLiteral("####");
    int m_afterOsmos2Btn = 0;
    bool m_afterOsmos2Running = false;

    int m_osmos1Btn = 0;
    bool m_osmos1Running = false;
    QString m_osmos1PressTxt = QStringLiteral("####");
    int m_osmos2Btn = 0;
    bool m_osmos2Running = false;

    double m_dirtyWaterLevel = 0;
    QString m_dirtyWaterLevelTxt = QStringLiteral("####");
    double m_osmosWaterLevel = 0;
    QString m_osmosWaterLevelTxt = QStringLiteral("####");
    int m_osmosStatus = 0;

    bool m_connectLost = true;
    void setConnectLost(bool lost);
};

