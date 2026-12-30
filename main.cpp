#include <QApplication>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QDir>
#include <QLockFile>
#include <QtWidgets/QMessageBox>


#include "src/c_file/meta/income_data.h"
#include "src/c_file/custom_animation/rotationanimation_cast.h"
#include "src/c_file/data_clases/water_basts_cene.h"
#include "src/c_file/data_clases/compressor_scene.h"
#include "src/c_file/data_clases/basement_scene.h"
#include "src/c_file/data_clases/middle_line_scene.h"
#include "src/c_file/alarms/alarm_main/alarm_controller.h"
#include "src/c_file/API_worker/api_worker.h"


int main(int argc, char *argv[])
{
    // NEXT: AlarmManager (ядро + плоска модель з id, прототип кліку на 3 фейкових аваріях)
    qmlRegisterType<RotationAnimationCast>("CustomComponents", 1, 0, "RotationAnimationCast");
    qRegisterMetaType<IncomeDataPtr>(); // розумний вказівник на дані від вебсоекту
    qRegisterMetaType<NodeChangesPtr>();
    qRegisterMetaType<Subscription>();

    QApplication app(argc, argv);

    AlarmController alControl;
    WaterBastScene waterScene;
    alControl.setNext(waterScene);

    CompressorScene compScene;
    waterScene.setNext(compScene);

    BasementScene besmScene;
    compScene.setNext(besmScene);
    MiddleLineScene middleLineScene;
    besmScene.setNext(middleLineScene);

    APIClient websocketClient;

    websocketClient.initFirstDataClass(alControl);


    QString lockFilePath = QDir::tempPath() + "/KipScadaRevork.lock";

    QLockFile lockFile(lockFilePath);
    lockFile.setStaleLockTime(0); // 0 мс — видаляти старі "завислі" блокування одразу

    if (!lockFile.tryLock()) {
        QMessageBox::warning(nullptr, "Увага", "Програма вже запущена!");
        return 1;
    }

    QQmlApplicationEngine engine;

    websocketClient.initInEngine(engine);
    waterScene.initInEngine(engine);
    compScene.initInEngine(engine);
    besmScene.initInEngine(engine);
    middleLineScene.initInEngine(engine);
    alControl.initInEngine(engine);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("KipScadaRevork", "Main");

    return app.exec();
}
