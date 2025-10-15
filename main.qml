import QtQuick 2.9
import QtQuick.Controls 2.2
import kronstadt 1.0
import QtQuick.Layouts 1.3
import QtQuick.Controls.Material 2.2
import QtQuick.Dialogs 1.2

ApplicationWindow {
    id: root
    visible: true
    width: 1280
    height: 768
    title: qsTr("Kronstadt")

    Material.theme: (themeSwitch.checked ? Material.Dark
                                         : Material.Light)

    signal load(url fileName);

    function warn(warning) {
        toolTip.text = warning.toString();
        toolTip.open();
    }

    header: ToolBar {
        Label {
            text: "Kronstadt"
            anchors.centerIn: parent
            font.pixelSize: 25
            font.italic: true
        }
    }

    footer: RowLayout {
        spacing: 10
        Button {
            id: loadButton
            flat: true
            Layout.minimumWidth: 200
            text: "Загрузить"
        }
        SwitchDelegate {
            id: themeSwitch
            text: "Темная тема"
            checked: true
        }
        CheckDelegate {
            id: shipCheck
            text: "Корабль"
            checked: true
            onCheckedChanged: {
                widget.visibleShip = checked;
                widget.update();
            }
        }
        CheckDelegate {
            id: sizeCheck
            text: "Размеры"
            checked: true
            onCheckedChanged: {
                widget.visibleSize = checked;
                widget.update();
            }

        }
        CheckDelegate {
            id: spectatorsCheck
            text: "Наблюдатели"
            checked: true
            onCheckedChanged: {
                widget.visibleSpectators = checked;
                widget.update();
            }
        }
        CheckDelegate {
            id: waterLineCheck
            text: "Линия воды"
            checked: true
            onCheckedChanged: {
                widget.visibleWaterLine = checked;
                widget.update();
            }
        }
        Slider {
            id: scaleSlider
            snapMode: Slider.SnapOnRelease
            property int widgetScaleCount: 4;
            stepSize: 1
            value: 1
            from: 0
            to: widgetScaleCount
            onValueChanged: {
                widget.visibleScale = value;
            }
        }
        Item {
            Layout.fillWidth: true
        }
        ToolTip {
            id: toolTip
            timeout: 800
        }
    }

    contentData: Widget {
        id: widget
        objectName: "Kronstadt.Qml.Widget"
        anchors.fill: parent
        MouseArea {
            anchors.fill: parent
            drag.target: parent
            drag.axis: Drag.XandYAxis
            onPressed: {
                mouse.accepted = false;
            }
            onWheel: {
                if(wheel.angleDelta.y > 0) {
                    scaleSlider.increase();
                }
                if(wheel.angleDelta.y < 0) {
                    scaleSlider.decrease();
                }
                widget.update();
            }
        }
    }

    FileDialog {
        id: fileDialog
        title: "Выбирете"
        folder: shortcuts.home
    }

    Connections {
        target: loadButton
        onClicked: {
            fileDialog.open();
        }
    }

    Connections {
        target: fileDialog
        onAccepted: {
            root.load(fileDialog.fileUrl);
            fileDialog.close();
        }
        onRejected: {
            fileDialog.close();
        }
    }

    Connections {
        target: themeSwitch
        onCheckedChanged: {
            if(themeSwitch.checked) {
                widget.mainColor = WidgetColor.White;
            } else {
                widget.mainColor = WidgetColor.Black;
            }
        }
    }
}
