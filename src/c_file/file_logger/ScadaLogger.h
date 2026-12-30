#pragma once

#include <QString>
#include <QMutex>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QTextStream>

class ScadaLogger {
public:
    // Отримання єдиного екземпляра (сінглтон)
    static ScadaLogger& instance() {
        static ScadaLogger logger;
        return logger;
    }

    // Головний метод для запису логу
    static void write(const QString &message) {
        instance().appendLog(message);
    }

    // Видаляємо копіювання та присвоєння
    ScadaLogger(const ScadaLogger&) = delete;
    ScadaLogger& operator=(const ScadaLogger&) = delete;

private:
    ScadaLogger() = default;
    ~ScadaLogger() = default;

    void appendLog(const QString &message) {
        QMutexLocker locker(&m_mutex);

        QDateTime now = QDateTime::currentDateTime();
        QString year = now.toString("yyyy");
        QString month = now.toString("MM");
        QString dayFile = now.toString("dd") + ".txt";

        // Формуємо шлях: logs/YYYY/MM
        QString dirPath = QString("logs/%1/%2").arg(year, month);

        QDir dir;
        if (!dir.exists(dirPath)) {
            if (!dir.mkpath(dirPath)) {
                return; // Не вдалося створити папки
            }
        }

        // Відкриваємо файл на дозапис у кінець
        QString filePath = dirPath + "/" + dayFile;
        QFile file(filePath);
        if (file.open(QIODevice::Append | QIODevice::Text)) {
            QTextStream stream(&file);
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
            stream.setCodec("UTF-8");
#endif
            // Формат: [14:45:30.123] Повідомлення
            QString timestamp = now.toString("[HH:mm:ss]");
            stream << timestamp << " " << message << "\n";
            file.close();
        }
    }

    QMutex m_mutex;
};