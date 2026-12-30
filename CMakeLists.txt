cmake_minimum_required(VERSION 3.16)

project(KipScadaRevork VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick Widgets WebSockets)

qt_standard_project_setup(REQUIRES 6.10)

# Content of downloaded design from Figma to Qt or similar
if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/importedcontent)
endif()

qt_add_executable(appKipScadaRevork
    main.cpp
)

qt_add_qml_module(appKipScadaRevork
    URI KipScadaRevork
    QML_FILES
        Main.qml
        SOURCES src/c_file/data_clases/qml_data_interfase.h
        SOURCES src/c_file/meta/income_data.h
        SOURCES src/c_file/data_clases/water_basts_cene.h src/c_file/data_clases/water_basts_cene.cpp
        QML_FILES src/qml_file/WaterBastScene/WaterBastSceneMain.qml
        SOURCES src/c_file/data_clases/compressor_scene.h src/c_file/data_clases/compressors_cene.cpp
        SOURCES src/c_file/API_worker/api_worker.h src/c_file/API_worker/api_worker.cpp
        QML_FILES src/qml_file/CompressorScene/CompressorScene.qml
        QML_FILES src/qml_file/CompressorScene/IceCoolersGroup.qml
        SOURCES src/c_file/custom_animation/rotationanimation_cast.h src/c_file/custom_animation/rotationanimation_cast.cpp
        QML_FILES src/qml_file/CompressorScene/ChillerCollerGroup.qml
        QML_FILES src/qml_file/CompressorScene/ChillerFan.qml
        QML_FILES src/qml_file/CompressorScene/FanStatusText.qml
        QML_FILES src/qml_file/CompressorScene/TemperatureText.qml
        QML_FILES src/qml_file/CompressorScene/Grabber.qml
        QML_FILES src/qml_file/CompressorScene/WaterPump.qml
        QML_FILES src/qml_file/CompressorScene/TempertureRectangle.qml
        QML_FILES src/qml_file/CompressorScene/CompresorsRect.qml
        QML_FILES src/qml_file/CompressorScene/CpmStateRect.qml
        QML_FILES src/qml_file/CompressorScene/ChillerPlate.qml
        QML_FILES src/qml_file/CompressorScene/IcePlates.qml
        SOURCES src/c_file/data_clases/basement_scene.h src/c_file/data_clases/basement_scene.cpp
        QML_FILES src/qml_file/BasementScene/BasementScene.qml
        QML_FILES src/qml_file/BasementScene/FreqPump.qml
        QML_FILES src/qml_file/BasementScene/OsmosAnim.qml
        QML_FILES src/qml_file/BasementScene/OsmosStatusText.qml
        SOURCES src/c_file/data_clases/middle_line_scene.h src/c_file/data_clases/middle_line_scene.cpp
        QML_FILES src/qml_file/MiddleLineScene/MiddleVoltageScene.qml
        QML_FILES src/qml_file/MiddleLineScene/OtherMiddleLineData.qml
        QML_FILES src/qml_file/MiddleLineScene/MiddleVoltageCanvas.qml
        QML_FILES src/qml_file/MiddleLineScene/PhaseCurrent.qml
        QML_FILES src/qml_file/MiddleLineScene/VoltageBetweenPhases.qml
        QML_FILES src/qml_file/MainViev.qml
        QML_FILES src/qml_file/Other/ConnectingLost.qml
        SOURCES src/c_file/alarms/alarm_clases/alarm_handler_interface.h
        SOURCES src/c_file/alarms/alarm_clases/equal_alarm.h
        SOURCES src/c_file/file_logger/ScadaLogger.h
        SOURCES src/c_file/alarms/alarm_clases/AlarmFabric.h
        SOURCES src/c_file/alarms/alarm_main/alarm_controller.h src/c_file/alarms/alarm_main/alarm_controller.cpp
        QML_FILES src/qml_file/SupItems/ServerErr/ServerErr.qml
        QML_FILES src/qml_file/SupItems/AlarmScreen/AlarmScreen.qml
        SOURCES src/c_file/alarms/alarm_main/alarm_model.h
        QML_FILES src/qml_file/AlarmModule/MainModule/AlarmModelView.qml
        QML_FILES src/qml_file/AlarmModule/MainModule/EditModule.qml
        QML_FILES src/qml_file/AlarmModule/plugins/EqualAlarm.qml
        SOURCES src/c_file/alarms/alarm_clases/hysteresis_alarm.h
        QML_FILES src/qml_file/AlarmModule/plugins/FieldBox.qml
        QML_FILES src/qml_file/AlarmModule/plugins/HysteresisAlarm.qml
        SOURCES src/c_file/alarms/alarm_clases/osmos_alarm.h
        QML_FILES src/qml_file/AlarmModule/plugins/OsmosAlarm.qml
        SOURCES src/c_file/alarms/alarm_clases/average_alarm.h
        QML_FILES src/qml_file/AlarmModule/plugins/AverageAlarm.qml
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appKipScadaRevork PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appKipScadaRevork
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appKipScadaRevork PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::Widgets
    Qt6::WebSockets
)
target_link_libraries(appKipScadaRevork PRIVATE Qt6::Widgets)

install(TARGETS appKipScadaRevork
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
