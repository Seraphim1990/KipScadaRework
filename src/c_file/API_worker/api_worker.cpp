#include "api_worker.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QNetworkReply>
#include <QSettings>
#include <QTimer>
#include <qfile.h>
#include <qqmlcontext.h>
#include <qurlquery.h>

#include "../alarms/alarm_main/alarm_controller.h"


APIClient::APIClient(QObject *parent):
    QObject(parent),
    m_liveWebSocket(),
    m_networkMenager(),
    m_tags()
{
    QJsonObject l;

    l["username"] = "Scada_kip";
    l["password"] = "SDF786SDFlk_98S"; // я в курсі про хадкод логіна і пароля!!!!!
    m_login = QJsonDocument(l).toJson(QJsonDocument::Compact);

    QString urlAuthBase ("http://%1:%2/auth/%3");
    QString urlBit("http://%1:%2/bit");
    QSettings setting("setting/settings.ini", QSettings::IniFormat);

    login_req = QNetworkRequest(QUrl(urlAuthBase.arg(setting.value("hostAddr").toString()).arg(setting.value("hostPort").toInt()).arg("login")));
    login_req.setTransferTimeout(5000);
    refresh_req = QNetworkRequest(QUrl(urlAuthBase.arg(setting.value("hostAddr").toString()).arg(setting.value("hostPort").toInt()).arg("refresh_token")));
    refresh_req.setTransferTimeout(5000);
    m_bit = QNetworkRequest(QUrl(urlBit.arg(setting.value("hostAddr").toString()).arg(setting.value("hostPort").toInt())));
    m_bit.setTransferTimeout(5000);

    QString urlStringBase("ws://%1:%2/live_data");
    m_dataUrl = urlStringBase.arg(setting.value("hostAddr").toString()).arg(setting.value("hostPort").toInt());
    connect(&m_bitTimer, &QTimer::timeout, this, &APIClient::sendBit);

    connect(&m_liveWebSocket, &QWebSocket::disconnected, this, [this]() {
        // Якщо ми вже в процесі відновлення, НЕ запускаємо нові таймери, щоб не створювати лавину!
        if (m_isReconnecting) return;

        m_isReconnecting = true;

        // Даємо мережевому стеку ОС 2 секунди "продихатися" після відновлення інету
        QTimer::singleShot(2000, this, [this]() {
            refresh();
        });
    });
    connect(&m_liveWebSocket, &QWebSocket::connected, this, &APIClient::liveWebSocketConnected);
    connect(&m_liveWebSocket, &QWebSocket::textMessageReceived,this, &APIClient::onLiveTextMessageReceived);

    m_serverErr = true;
}
void APIClient::initInEngine(QQmlApplicationEngine &engine)
{
    engine.rootContext()->setContextProperty("APIClient", this);
}

void APIClient::runAPISWorker()
{
    emit getTags();
}
void APIClient::login()
{
    login_req.setHeader(QNetworkRequest::ContentTypeHeader,"application/json");
    QNetworkReply *reply = m_networkMenager.post(login_req, m_login);

    connect(reply, &QNetworkReply::finished, this, &APIClient::onLogin);
}

void APIClient::refresh()
{
    QJsonObject obj;
    obj["refresh_token"] = m_refresh_token;

    QByteArray body =
        QJsonDocument(obj).toJson(QJsonDocument::Compact);

    refresh_req.setHeader(
        QNetworkRequest::ContentTypeHeader,
        "application/json");

    QNetworkReply *reply =
        m_networkMenager.post(refresh_req, body);

    connect(reply,
            &QNetworkReply::finished,
            this,
            &APIClient::onRefresh);
}

void APIClient::receiveSubscibe(Subscription sub)
{
    sub.tags.removeDuplicates();
    sub.nodes.erase(std::unique(sub.nodes.begin(), sub.nodes.end()), sub.nodes.end()); // після sort
    m_tags = std::move(sub.tags);
    m_nodes = std::move(sub.nodes);
    if (m_liveWebSocket.state() == QAbstractSocket::ConnectedState) {
        liveWebSocketConnected();
    } else if (!m_isReconnecting) {
        login();
        m_bitTimer.start(10000);
    }
}
void APIClient::liveWebSocketConnected()
{
    m_isReconnecting = false;
    QJsonObject request;

    QJsonArray nodes;
    for (int id : m_nodes) nodes.append(id);
    request["nodes"] = nodes;


    QJsonArray values;
    for (const QString &tag : m_tags)
        values.append(tag);

    request["values"] = values;
    request["devices"] = QJsonArray();

    m_liveWebSocket.sendTextMessage(
        QString::fromUtf8(
            QJsonDocument(request).toJson(QJsonDocument::Compact)));
}

void APIClient::onLiveTextMessageReceived(const QString &message)
{
    QJsonParseError parseError;
    QJsonDocument doc =
        QJsonDocument::fromJson(message.toUtf8(), &parseError);

    if (parseError.error != QJsonParseError::NoError)
        return;

    if (!doc.isObject())
        return;

    QJsonObject root = doc.object();

    if (parseError.error != QJsonParseError::NoError) {
        // Це був не JSON, а просто текст
        return;
    }
    if (root.contains("values")) {
        QJsonArray values = root["values"].toArray();

        IncomeData newData;

        for (const auto &v : values)
        {
            auto obj = v.toObject();
            double val = obj["value"].toDouble();
            if (val < -1.79769e+300) {
                newData.insert(obj["tag"].toString(), std::nullopt);
            } else {
                newData.insert(obj["tag"].toString(), val);
            }
        }
        IncomeDataPtr res = std::make_shared<const IncomeData>(std::move(newData));
        emit dataReady(std::move(res));
    }

    if (root.contains("nodes")) {
        NodeChanges ch;
        for (const auto& v : root["nodes"].toArray()) {
            const auto o = v.toObject();
            ch.insert(o["id"].toInt(), parseNodeState(o["state"].toString()));
        }
        emit nodeReady(std::make_shared<const NodeChanges>(std::move(ch)));
    }
}
void APIClient::connectLiveSocket()
{
    QUrl url = m_dataUrl;
    QUrlQuery query;
    query.addQueryItem("token", m_access_token);
    url.setQuery(query);

    // ВАЖЛИВО: Перед закриттям відключаємо сигнали,
    // щоб abort() не викликав наш же лямбда-слот disconnected!
    m_liveWebSocket.blockSignals(true);

    if (m_liveWebSocket.state() != QAbstractSocket::UnconnectedState) {
        m_liveWebSocket.abort();
    }

    m_liveWebSocket.blockSignals(false); // Вмикаємо сигнали назад для нового з'єднання

    m_liveWebSocket.open(url);
}

void APIClient::onLogin()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) {return;}
    reply->deleteLater();

    if(reply->error() == QNetworkReply::NoError) {
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());

        if (!doc.isObject()) return;

        QJsonObject obj = doc.object();

        m_access_token = obj["access_token"].toString();
        m_refresh_token = obj["refresh_token"].toString();
        if(!m_bitTimer.isActive()) m_bitTimer.start(10000);
        if (m_serverErr) {
            m_serverErr = false;
            emit serverErrChanged();
        }
        connectLiveSocket();
    }
    else {
        QTimer::singleShot(5000, this, &APIClient::login);
    }
}
void APIClient::onRefresh()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) { return; }

    // Гарантуємо очищення пам'яті після завершення цієї функції
    reply->deleteLater();

    int httpStatus = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    QNetworkReply::NetworkError error = reply->error();

    // Обробка успішної відповіді 200 OK
    if (error == QNetworkReply::NoError && httpStatus == 200)
    {
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        m_access_token = doc.object()["access_token"].toString();

        if (!m_access_token.isEmpty()) {
            if(!m_bitTimer.isActive()) m_bitTimer.start(10000);
            if (m_serverErr) {
                m_serverErr = false;
                emit serverErrChanged();
            }
            connectLiveSocket();
        } else {
            login(); // Токен порожній або некоректний JSON
        }
        return;
    }

    // Якщо токен застарів (401 / 403) або це помилка клієнта
    if (httpStatus == 401 || httpStatus == 403)
    {
        login();
        return;
    }

    // Решта помилок (проблеми з мережею, 5xx сервера тощо) -> повторна спроба
    // TODO: Додайте лічильник спроб, щоб уникнути нескінченного циклу
    QTimer::singleShot(5000, this, &APIClient::refresh);
}

void APIClient::sendBit()
{
    m_bit.setHeader(QNetworkRequest::ContentTypeHeader,"application/json");
    QNetworkReply *reply = m_networkMenager.get(m_bit);

    connect(reply, &QNetworkReply::finished, this, &APIClient::onBitRecieved);
}

void APIClient::onBitRecieved()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    reply->deleteLater();

    int httpStatus = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    if (reply->error() == QNetworkReply::NoError && httpStatus == 200) {
        return;
    }

    if (!m_serverErr) {
        m_serverErr = true;
        emit serverErrChanged();
    }
    m_bitTimer.stop();
    m_liveWebSocket.abort();

}

bool APIClient::serverErr() const
{
    return m_serverErr;
}

void APIClient::initFirstDataClass(QMLDataInterfase &unit)
{
    QObject::connect(this, &APIClient::dataReady, &unit, &QMLDataInterfase::receiveData, Qt::UniqueConnection);
    QObject::connect(this, &APIClient::nodeReady, &unit, &QMLDataInterfase::receiveNodes, Qt::UniqueConnection);
    QObject::connect(this, &APIClient::getTags, &unit, &QMLDataInterfase::getNextTagsReceived, Qt::UniqueConnection);
    QObject::connect(&unit, &QMLDataInterfase::sendSubscription, this, &APIClient::receiveSubscibe, Qt::UniqueConnection);

    if (auto alarmCtrl = qobject_cast<AlarmController*>(&unit)) {
        connect(alarmCtrl, &AlarmController::throwTagState, this, &APIClient::onLiveTextMessageReceived, Qt::UniqueConnection);
    }
}

void APIClient::setTags(QList<QString> newTags)
{
    m_tags.append(newTags);
}




