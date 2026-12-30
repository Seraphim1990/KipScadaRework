#pragma once
#include <QAbstractListModel>
#include <QDateTime>
#include <QJsonDocument>
#include <QTimer>
#include "../alarm_clases/alarm_handler_interface.h"

class AlarmModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Role { TagRole = Qt::UserRole + 1, TextRole, ValueRole, ActiveRole, TypeRole, ConfigRole, IgnoreRole, TimeLeftRole };

    using Handler = std::shared_ptr<AlarmHandlerInterface>;
    explicit AlarmModel(QObject* parent = nullptr) : QAbstractListModel(parent), m_tickTimer()
    {
        m_tickTimer.setInterval(1000);
        QObject::connect(&m_tickTimer, &QTimer::timeout, this, &AlarmModel::tick);
    }

    int rowCount(const QModelIndex& parent = {}) const override {
        return parent.isValid() ? 0 : m_items.size();
    }

    QVariant data(const QModelIndex& idx, int role) const override {
        if (!idx.isValid() || idx.row() >= m_items.size()) return {};
        const Handler& h = m_items[idx.row()];
        switch (role) {
        case TagRole:    return h->tag();
        case TextRole:   return h->alarmTxt();
        case ValueRole:  return h->currenStateValueTxt();
        case ActiveRole: return h->hasAlarm();
        case TypeRole:   return h->type();
        case ConfigRole: {
            const auto cfg = h->save();            // для форми редагування
            return cfg ? QString::fromUtf8(QJsonDocument(*cfg).toJson(QJsonDocument::Compact)) : QString();
            }
        case IgnoreRole:   return h->isIgnored();
        case TimeLeftRole: return h->timeLeftTxt();
        }
        return {};
    }

    QHash<int, QByteArray> roleNames() const override {
        return { {TagRole, "tag"}, {TextRole, "alarmText"}, {ValueRole, "valueTxt"},
                {ActiveRole, "active"}, {TypeRole, "alarmType"}, {ConfigRole, "config"},
                {IgnoreRole, "ignore"}, {TimeLeftRole, "timeLeft"} };
    }

    void setItems(const QList<Handler>& items) {      // залпова заміна
        beginResetModel();
        m_items = items;
        endResetModel();
    }

    void touch(int row) {                              // рядок змінився
        if (!m_awake || row < 0 || row >= m_items.size()) return;
        const auto i = index(row);
        emit dataChanged(i, i, {ValueRole, ActiveRole});
    }
    void ignoreChanged(const QString& tag) {
        for (int i = 0; i < m_items.size(); ++i) {
            if (m_items[i]->tag() == tag) {
                const auto idx = index(i);
                emit dataChanged(idx, idx, {IgnoreRole, TimeLeftRole});
                return;
            }
        }
    }

    void setAwake(bool on) {
        if (m_awake == on) return;
        m_awake = on;
        if (on) {
            if (!m_items.isEmpty())
                emit dataChanged(index(0), index(m_items.size() - 1));
            tick();                       // текст залишку одразу, без очікування секунди
            m_tickTimer.start();
        } else {
            m_tickTimer.stop();
        }
    }

private slots:
private slots:
    void tick() {
        const qint64 now = QDateTime::currentSecsSinceEpoch();   // один виклик годинника на тік
        for (int i = 0; i < m_items.size(); ++i) {
            if (m_items[i]->isIgnored() && m_items[i]->updateIgnoredTime(now)) {
                const auto idx = index(i);
                emit dataChanged(idx, idx, {TimeLeftRole});
            }
        }
    }

private:
    QList<Handler> m_items;
    bool m_awake = false;
    QTimer m_tickTimer;
};