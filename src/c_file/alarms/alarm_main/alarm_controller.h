#pragma once
#include "../../data_clases/qml_data_interfase.h"
#include "../alarm_clases/AlarmFabric.h"
#include "../alarm_clases/alarm_handler_interface.h"
#include "alarm_model.h"

#include <QTimer>


class AlarmController: public QMLDataInterfase
{
    Q_OBJECT
    Q_PROPERTY(QString alarmTxt READ alarmTxt NOTIFY alarmTxtChanged FINAL)
    Q_PROPERTY(int alarmCount READ alarmCount NOTIFY alarmCountChanged FINAL)
    Q_PROPERTY(QObject* model READ model CONSTANT FINAL)
public:
    AlarmController(QObject* parent = nullptr);
    void initInEngine(QQmlApplicationEngine &engine) override;

    QString alarmTxt() const;
    int alarmCount() const;
    QObject* model() { return &m_model; }

    Q_INVOKABLE bool submit(const QString& json);
    Q_INVOKABLE void setViewActive(bool on) { m_model.setAwake(on); }
    Q_INVOKABLE void throwState(QString tag, double value);
    Q_INVOKABLE void updateStates();
    Q_INVOKABLE void initIgnoreAlarm(const QString& tag, int minutes); // TODO
    Q_INVOKABLE void stopIgnoreAlarm(const QString& tag); // TODO

signals:
    void alarmTxtChanged();
    void alarmCountChanged();
    void alarm();

    void throwTagState(QString newJson);
private slots:
    void ignoreTimeFinished(); // TODO

protected:
    void dataProcess(const IncomeDataPtr &newData) override;

private:
    QHash<QString, Handler> m_alarms;
    QList<QString> m_ignoredTags;
    HandlerList m_alList;
    AlarmModel m_model;
    QHash<QString, int> m_rows;

    void updateAlarms();
    QString m_alarmTxt;
    int m_alarmCount;

    void updateModel();
    QTimer m_alarmTimer;
    bool releaseIgnore(const QString& tag);
    void rescheduleIgnore();
};

