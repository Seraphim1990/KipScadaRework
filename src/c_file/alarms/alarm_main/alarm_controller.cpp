#include "alarm_controller.h"

#include <QResource>
namespace {
constexpr int kLimitHour = 8;   // ігнор не переходить межу зміни

qint64 calcUntil(qint64 now, int minutes) {
    const QDateTime nowDt = QDateTime::fromSecsSinceEpoch(now);
    QDateTime limit(nowDt.date(), QTime(kLimitHour, 0));
    if (nowDt.time() >= QTime(kLimitHour, 0)) limit = limit.addDays(1);
    return qMin(now + qint64(minutes) * 60, limit.toSecsSinceEpoch());
}
}

AlarmController::AlarmController(QObject *parent):
    QMLDataInterfase(parent),
    m_alList(),
    m_alarmCount(0),
    m_alarmTxt("Якато аварія"),
    m_model(),
    m_ignoredTags(),
    m_alarmTimer()
{
    QResource::registerResource("Resourses/Alarm.rcc");
    if (auto set = AlarmFabric::load()) m_alList = std::move(*set);
    updateAlarms();
    updateModel();
    // конструктор (додати)
    m_alarmCount = 0;
    m_alarmTimer.setSingleShot(true);
    m_alarmTimer.setTimerType(Qt::VeryCoarseTimer);
    connect(&m_alarmTimer, &QTimer::timeout, this, &AlarmController::ignoreTimeFinished);
}

void AlarmController::initInEngine(QQmlApplicationEngine &engine)
{
    engine.rootContext()->setContextProperty("AlarmController", this);
}

void AlarmController::dataProcess(const IncomeDataPtr &newData)
{
    for (auto it = newData->cbegin(); it != newData->cend(); ++it) {
        if (auto al = m_alarms.find(it.key()); al != m_alarms.end()) {
            switch ((*al)->handle(it.value())) {
            case AlarmResult::None:
                break;
            case AlarmResult::ValueChanged:
                m_model.touch(m_rows.value((*al)->tag(), -1));
                break;
            case AlarmResult::Raised:
                ScadaLogger::write(QString("Аварія: %1").arg((*al)->tag()));
                m_alarmCount++;
                m_model.touch(m_rows.value((*al)->tag(), -1));
                emit alarmCountChanged();
                if (!(*al)->isIgnored()) {          // ігнор глушить лише сирену і вікно
                    m_alarmTxt = (*al)->alarmTxt();
                    emit alarmTxtChanged();
                    emit alarm();
                }
                break;
            case AlarmResult::Cleared:
                ScadaLogger::write(QString("Скидання аварії: %1").arg((*al)->tag()));
                m_alarmCount--;
                m_model.touch(m_rows.value((*al)->tag(), -1));
                emit alarmCountChanged();
                break;
            }
        }
    }
}

void AlarmController::updateAlarms()
{
    m_alarms.clear();
    m_keys.clear();
    for (int i = 0; i < m_alList.size(); i++) {
        auto al = m_alList[i];
        m_alarms.insert((*al).tag(), al);
        m_keys.insert((*al).tag(), [](std::optional<double> v){}); // для інтерфейсу
    }
}

void AlarmController::updateModel()
{
    m_rows.clear();
    for (int i = 0; i < m_alList.size(); ++i)
        m_rows.insert(m_alList[i]->tag(), i);
    m_model.setItems(m_alList);
}

QString AlarmController::alarmTxt() const
{
    return m_alarmTxt;
}

int AlarmController::alarmCount() const
{
    return m_alarmCount;
}

bool AlarmController::submit(const QString &json)
{
    if (auto set = AlarmFabric::apply(json)) {
        QList<AlarmState> saveState;
        for (const auto& hdl : m_alList) {
            saveState.append(hdl->getState());
        }
        m_alList = std::move(*set);
        updateAlarms();
        int middleCount = 0;
        for (auto state = saveState.cbegin(); state != saveState.cend(); ++state) {
            if(auto hdl = m_alarms.find(state->tag); hdl != m_alarms.cend()) {
                hdl.value()->setState(*state);
                if (state->alarmState) {
                    middleCount++;
                }
            }
        }
        if(middleCount != m_alarmCount) {
            m_alarmCount = middleCount;
            emit alarmCountChanged();
        }
        getNextTagsReceived();
        m_ignoredTags.clear();
        for (const auto& h : std::as_const(m_alList))
            if (h->isIgnored()) m_ignoredTags.append(h->tag());
        rescheduleIgnore();
        updateModel();
        return true;
    }
    return false;
}

void AlarmController::throwState(QString tag, double value)
{

    QString textMessage = QString("{\"values\": [{\"tag\": \"%1\",\"value\": %2}]}")
        .arg(tag)
        .arg(value, 0, 'f', 2);
    emit throwTagState(textMessage);
}

void AlarmController::updateStates()
{
    getNextTagsReceived();
}
void AlarmController::initIgnoreAlarm(const QString& tag, int minutes)
{
    auto it = m_alarms.find(tag);
    if (it == m_alarms.end() || minutes <= 0) return;

    const qint64 now = QDateTime::currentSecsSinceEpoch();
    (*it)->setIgnored(true);
    (*it)->setIgnoreUntil(calcUntil(now, minutes));
    (*it)->updateIgnoredTime(now);
    if (!m_ignoredTags.contains(tag)) m_ignoredTags.append(tag);

    m_model.ignoreChanged(tag);
    rescheduleIgnore();
}
bool AlarmController::releaseIgnore(const QString& tag)
{
    m_ignoredTags.removeAll(tag);
    auto it = m_alarms.find(tag);
    if (it == m_alarms.end()) return false;

    (*it)->setIgnored(false);
    m_model.ignoreChanged(tag);
    if (!(*it)->hasAlarm()) return false;

    m_alarmTxt = (*it)->alarmTxt();
    return true;
}

void AlarmController::stopIgnoreAlarm(const QString& tag)
{
    const bool active = releaseIgnore(tag);
    rescheduleIgnore();
    if (active) { emit alarmTxtChanged(); emit alarm(); }
}

void AlarmController::ignoreTimeFinished()
{
    const qint64 now = QDateTime::currentSecsSinceEpoch();
    bool siren = false;

    const QList<QString> tags = m_ignoredTags;     // копія: releaseIgnore міняє список
    for (const QString& tag : tags) {
        auto it = m_alarms.constFind(tag);
        if (it != m_alarms.cend() && (*it)->ignoredUntil() > now) continue;  // ще рано
        siren = releaseIgnore(tag) || siren;
    }
    rescheduleIgnore();
    if (siren) { emit alarmTxtChanged(); emit alarm(); }   // один раз за прохід
}

void AlarmController::rescheduleIgnore()
{
    m_alarmTimer.stop();
    qint64 nearest = std::numeric_limits<qint64>::max();
    for (const QString& tag : std::as_const(m_ignoredTags)) {
        auto it = m_alarms.constFind(tag);
        if (it != m_alarms.cend()) nearest = qMin(nearest, (*it)->ignoredUntil());
    }
    if (nearest == std::numeric_limits<qint64>::max()) return;

    const qint64 ms = qMax<qint64>(0, (nearest - QDateTime::currentSecsSinceEpoch()) * 1000);
    m_alarmTimer.start(int(qMin<qint64>(ms, std::numeric_limits<int>::max())));
}
