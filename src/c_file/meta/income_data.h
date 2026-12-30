#pragma once

#include<QHash>
#include<QString>
#include<QMetaType>

#include<memory>
#include<optional>

enum class NodeState { Unknown, Connected, UnConnected, Connecting };
using NodeChanges    = QHash<int, NodeState>;
using NodeChangesPtr = std::shared_ptr<const NodeChanges>;

using IncomeData = QHash<QString, std::optional<double>>;
using IncomeDataPtr = std::shared_ptr<const IncomeData>;

struct Subscription {
    QStringList tags;
    QList<int>  nodes;
};

Q_DECLARE_METATYPE(IncomeDataPtr)
Q_DECLARE_METATYPE(NodeChangesPtr)
Q_DECLARE_METATYPE(Subscription)