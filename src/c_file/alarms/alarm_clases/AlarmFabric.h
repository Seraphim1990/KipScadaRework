#pragma once
#include "alarm_handler_interface.h"
#include "equal_alarm.h"
#include "hysteresis_alarm.h"
#include "osmos_alarm.h"
#include "average_alarm.h"

#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSaveFile>
#include <QSet>
#include <memory>
#include <optional>
using Handler = std::shared_ptr<AlarmHandlerInterface>;
using HandlerList = QList<Handler>;

class AlarmFabric {
public:

    // Запит менеджера: «дай поточний набір». nullopt: файл битий.
    static std::optional<HandlerList> load() {
        auto arr = readFile();
        if (!arr) return std::nullopt;
        return buildSet(*arr);
    }

    // Оновлення від QML:
    //   {"action":"remove","tag":"..."}      видалити
    //   {"type":"EQUAL", ...}                додати або замінити (за тегом)
    // nullopt: нічого не змінено, ні у файлі, ні в наборі.
    static std::optional<HandlerList> apply(const QString& conf) {
        const QJsonDocument doc = QJsonDocument::fromJson(conf.toUtf8());
        if (!doc.isObject()) {
            ScadaLogger::write("Конфігурація аварії: не JSON-об'єкт");
            return std::nullopt;
        }
        const QJsonObject req = doc.object();

        const bool remove = req["action"].toString() == "remove";
        QJsonObject newObj;                       // нормалізований запис для файлу
        QString tag = req["tag"].toString();

        if (!remove) {
            // 1. Спершу перевіряємо, що хочуть: створюємо й ініціалізуємо
            auto h = create(req["type"].toString());
            if (!h) {
                ScadaLogger::write("Конфігурація аварії: невідомий тип");
                return std::nullopt;
            }
            if (!h->init(req)) return std::nullopt;      // причину логує init
            auto saved = h->save();
            if (!saved) return std::nullopt;
            newObj = *saved;
            tag = newObj["tag"].toString();
        }
        if (tag.isEmpty()) {
            ScadaLogger::write("Конфігурація аварії: порожній тег");
            return std::nullopt;
        }

        // 2. Файл як істина: читаємо, міняємо в пам'яті
        auto arr = readFile();
        if (!arr) return std::nullopt;

        int pos = -1;
        for (int i = 0; i < arr->size(); ++i) {
            if ((*arr)[i].toObject()["tag"].toString() == tag) { pos = i; break; }
        }

        if (remove) {
            if (pos < 0) {
                ScadaLogger::write(QString("Видалення: аварії немає: %1").arg(tag));
                return std::nullopt;
            }
            arr->removeAt(pos);
        } else if (pos >= 0) {
            (*arr)[pos] = newObj;
        } else {
            arr->append(newObj);
        }

        // 3. Збираємо новий набір ДО запису: якщо щось не так, файл не чіпаємо
        auto set = buildSet(*arr);

        // 4. Пишемо атомарно і лише після цього віддаємо набір
        if (!writeFile(*arr)) return std::nullopt;
        return set;
    }

private:
    static constexpr const char* kPath = "setting/alarms.json";

    static Handler create(const QString& type) {
        if (type == "EQUAL")      return std::make_shared<EqualAlarm>();
        if (type == "HYSTERESIS") return std::make_shared<HysteresisAlarm>();
        if (type == "OSMOS") return std::make_shared<OsmosAlarm>();
        if (type == "AVERAGE") return std::make_shared<AverageAlarm>();
        return nullptr;
    }

    // Битий запис пропускаємо з логом, дубль тегу теж
    static HandlerList buildSet(const QJsonArray& arr) {
        HandlerList list;
        QSet<QString> seen;
        for (const auto& v : arr) {
            const QJsonObject obj = v.toObject();
            auto h = create(obj["type"].toString());
            if (!h || !h->init(obj)) {
                ScadaLogger::write(QString("Пропущено запис аварії: %1").arg(obj["tag"].toString()));
                continue;
            }
            if (seen.contains(h->tag())) {
                ScadaLogger::write(QString("Дубль тегу аварії: %1").arg(h->tag()));
                continue;
            }
            seen.insert(h->tag());
            list.append(h);
        }
        return list;
    }

    // Немає файлу: це норма (порожній набір). Битий файл: nullopt, щоб його не затерли.
    static std::optional<QJsonArray> readFile() {
        QFile file(kPath);
        if (!file.exists()) return QJsonArray();
        if (!file.open(QIODevice::ReadOnly)) {
            ScadaLogger::write(QString("Не вдалося відкрити %1: %2").arg(kPath, file.errorString()));
            return std::nullopt;
        }
        QJsonParseError err;
        const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &err);
        if (err.error != QJsonParseError::NoError || !doc.isArray()) {
            ScadaLogger::write(QString("Файл аварій пошкоджено: %1").arg(err.errorString()));
            return std::nullopt;
        }
        return doc.array();
    }

    // QSaveFile пише у тимчасовий файл і підміняє оригінал лише на commit()
    static bool writeFile(const QJsonArray& arr) {
        QDir().mkpath(QFileInfo(kPath).absolutePath());
        QSaveFile file(kPath);
        if (!file.open(QIODevice::WriteOnly)) {
            ScadaLogger::write(QString("Не вдалося відкрити для запису: %1").arg(file.errorString()));
            return false;
        }
        file.write(QJsonDocument(arr).toJson(QJsonDocument::Indented));
        if (!file.commit()) {
            ScadaLogger::write(QString("Не вдалося зберегти: %1").arg(file.errorString()));
            return false;
        }
        return true;
    }
};