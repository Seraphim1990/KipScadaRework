#pragma once

#include <QCoreApplication>
#include<QObject>
#include<QQmlApplicationEngine>
#include <QQmlContext>

#include "../meta/income_data.h"

class QMLDataInterfase: public QObject
{
    Q_OBJECT
public:
    QMLDataInterfase(QObject* parent = nullptr): QObject(parent), m_keys(), isNextConnected(false) {};

    virtual void initInEngine(QQmlApplicationEngine &engine) = 0;

    void setNext(QMLDataInterfase& nextUnit) {
        QObject::connect(this, &QMLDataInterfase::dataReady, &nextUnit, &QMLDataInterfase::receiveData, Qt::UniqueConnection);
        QObject::connect(this, &QMLDataInterfase::getNextTags, &nextUnit, &QMLDataInterfase::getNextTagsReceived, Qt::UniqueConnection);
        QObject::connect(this, &QMLDataInterfase::nodesReady, &nextUnit, &QMLDataInterfase::receiveNodes, Qt::UniqueConnection);
        QObject::connect(&nextUnit, &QMLDataInterfase::sendSubscription, this, &QMLDataInterfase::receiveSubscription, Qt::UniqueConnection);
        isNextConnected = true;
    }

signals:
    void dataReady(IncomeDataPtr newData);
    void nodesReady(NodeChangesPtr changes);
    void sendSubscription(Subscription sub);
    void getNextTags();

public slots:
    void receiveNodes(NodeChangesPtr changes) {
        nodeProcess(changes);
        emit nodesReady(std::move(changes));
    }
    void receiveData(IncomeDataPtr newData) {
        dataProcess(newData);
        emit dataReady(std::move(newData));
    }

    void receiveSubscription(Subscription sub) {
        sub.tags.append(m_keys.keys());
        sub.nodes.append(m_nodes.keys());
        emit sendSubscription(std::move(sub));
    }
    void getNextTagsReceived() {
        if (isNextConnected) emit getNextTags();
        else emit sendSubscription({m_keys.keys(), m_nodes.keys()});
    }

protected:
    bool isNextConnected;
    QHash<QString, std::function<void(std::optional<double>)>> m_keys;
    QHash<int, std::function<void(NodeState)>> m_nodes;

    virtual void dataProcess(const IncomeDataPtr& newData){
        for (auto it = newData->cbegin(); it != newData->cend(); ++it) {
            if (auto func = m_keys.find(it.key()); func != m_keys.end()) {
                func.value()(it.value());
            }
        }
    }

    virtual void nodeProcess(const NodeChangesPtr& changes) {
        for (auto it = changes->cbegin(); it != changes->cend(); ++it) {
            if (auto f = m_nodes.find(it.key()); f != m_nodes.end()) {
                f.value()(it.value());
            }
        }
    }
};