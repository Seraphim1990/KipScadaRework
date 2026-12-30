#pragma once
#include <QNetworkAccessManager>
#include <QObject>
#include <QWebSocket>
#include <QTimer>
#include <QQmlApplicationEngine>
#include "../meta/income_data.h"
#include "../data_clases/qml_data_interfase.h"

class AlarmMenager;

class APIClient: public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool serverErr READ serverErr NOTIFY serverErrChanged FINAL)
public:
    APIClient(QObject* parent = nullptr);
    void initInEngine(QQmlApplicationEngine& engine);
    bool serverErr() const;
    void initFirstDataClass(QMLDataInterfase& unit);
    void setTags(QList<QString> newTags);
    Q_INVOKABLE void runAPISWorker();

signals:
    void serverErrChanged();
    void dataReady(IncomeDataPtr newData);
    void nodeReady(NodeChangesPtr newNode);
    void getTags();

private:
    QWebSocket m_liveWebSocket;
    QList<QString> m_tags;
    QList<int> m_nodes;

    QString m_access_token;
    QString m_refresh_token;
    QString m_dataUrl;

    QByteArray m_login;

    QNetworkRequest login_req;
    QNetworkRequest refresh_req;
    QNetworkAccessManager m_networkMenager;
    QNetworkRequest m_bit;

    QTimer m_bitTimer;
    bool m_serverErr;
    bool m_isReconnecting = false;

    void connectLiveSocket();
    void login();
    void refresh();

private slots:
    void receiveSubscibe(Subscription sub);

    void liveWebSocketConnected();
    void onLiveTextMessageReceived(const QString &message);
    void onLogin();
    void onRefresh();
    void sendBit();
    void onBitRecieved();
    static NodeState parseNodeState(const QString& s)
    {
        if (s == "Connected")   return NodeState::Connected;
        if (s == "UnConnected") return NodeState::UnConnected;
        if (s == "Connecting")  return NodeState::Connecting;
        return NodeState::Unknown;   // нове значення enum на сервері не повинно ламати клієнт
    }
};

