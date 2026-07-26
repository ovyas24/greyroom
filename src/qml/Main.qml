// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts

ApplicationWindow {
    id: window

    readonly property color canvasColor: "#0f1110"
    readonly property color panelColor: "#171a18"
    readonly property color raisedPanelColor: "#202420"
    readonly property color hoverColor: "#292e29"
    readonly property color hairlineColor: "#303530"
    readonly property color primaryTextColor: "#eef1ec"
    readonly property color mutedTextColor: "#979e94"
    readonly property color accentColor: "#d2f56f"
    readonly property bool hasFolder:
        AppController.currentFolder.length > 0

    width: 1380
    height: 860
    minimumWidth: 1000
    minimumHeight: 660
    visible: true
    title: AppController.hasCurrentImage
        ? AppController.currentImageName + " — Greyroom"
        : "Greyroom"
    color: canvasColor

    FolderDialog {
        id: folderDialog
        title: "Open a photo folder"
        onAccepted: AppController.openFolder(selectedFolder)
    }

    FileDialog {
        id: exportDialog
        title: "Export rendered copy"
        fileMode: FileDialog.SaveFile
        nameFilters: [
            "JPEG image (*.jpg *.jpeg)",
            "PNG image (*.png)",
            "TIFF image (*.tif *.tiff)"
        ]
        defaultSuffix: "jpg"
        onAccepted: AppController.exportCurrent(selectedFile)
    }

    Action {
        id: openFolderAction
        text: "Open folder…"
        shortcut: StandardKey.Open
        onTriggered: folderDialog.open()
    }

    Action {
        id: exportAction
        text: AppController.busy ? "Exporting…" : "Export copy…"
        shortcut: "Ctrl+E"
        enabled: AppController.hasCurrentImage && !AppController.busy
        onTriggered: exportDialog.open()
    }

    component Divider: Rectangle {
        color: window.hairlineColor
    }

    component SectionLabel: Label {
        color: window.mutedTextColor
        font.pixelSize: 11
        font.weight: Font.DemiBold
        font.letterSpacing: 1.2
    }

    header: ToolBar {
        implicitHeight: 56
        background: Rectangle {
            color: window.panelColor
            border.color: window.hairlineColor
        }

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 18
            anchors.rightMargin: 18
            spacing: 12

            Label {
                text: "GREYROOM"
                color: window.primaryTextColor
                font.pixelSize: 15
                font.weight: Font.Bold
                font.letterSpacing: 1.8
            }

            Rectangle {
                implicitWidth: pocLabel.implicitWidth + 14
                implicitHeight: 23
                radius: 6
                color: window.raisedPanelColor
                border.color: window.hairlineColor

                Label {
                    id: pocLabel
                    anchors.centerIn: parent
                    text: "POC · v" + AppController.version
                    color: window.mutedTextColor
                    font.pixelSize: 10
                    font.weight: Font.DemiBold
                }
            }

            Item {
                Layout.fillWidth: true
            }

            Label {
                Layout.maximumWidth: 440
                text: window.hasFolder
                    ? AppController.currentFolder
                    : "Local files · originals untouched"
                color: window.mutedTextColor
                elide: Text.ElideMiddle
                horizontalAlignment: Text.AlignRight
            }

            Button {
                action: openFolderAction
            }

            Button {
                action: exportAction
                highlighted: true
            }
        }
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.preferredWidth: 252
            Layout.fillHeight: true
            color: window.panelColor

            ColumnLayout {
                anchors.fill: parent
                spacing: 0

                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.margins: 16
                    spacing: 10

                    SectionLabel {
                        text: "FOLDER"
                    }

                    Label {
                        Layout.fillWidth: true
                        text: window.hasFolder
                            ? AppController.currentFolder
                            : "Choose a folder to browse in place."
                        color: window.mutedTextColor
                        wrapMode: Text.Wrap
                        elide: Text.ElideMiddle
                        maximumLineCount: 2
                        font.pixelSize: 12
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        Label {
                            text: AppController.imageFiles.length + " photos"
                            color: window.primaryTextColor
                            font.pixelSize: 12
                        }

                        Item {
                            Layout.fillWidth: true
                        }
                    }
                }

                Divider {
                    Layout.fillWidth: true
                    implicitHeight: 1
                }

                ListView {
                    id: fileList
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: AppController.imageFiles
                    currentIndex: -1
                    boundsBehavior: Flickable.StopAtBounds

                    ScrollBar.vertical: ScrollBar {}

                    delegate: ItemDelegate {
                        required property string modelData

                        width: fileList.width
                        height: 43
                        leftPadding: 16
                        rightPadding: 12
                        highlighted:
                            modelData === AppController.currentImagePath
                        text: modelData.substring(
                            modelData.lastIndexOf("/") + 1
                        )
                        font.pixelSize: 12

                        contentItem: Label {
                            text: parent.text
                            color: parent.highlighted
                                ? window.primaryTextColor
                                : window.mutedTextColor
                            elide: Text.ElideMiddle
                            verticalAlignment: Text.AlignVCenter
                            font: parent.font
                        }

                        background: Rectangle {
                            color: parent.highlighted
                                ? window.raisedPanelColor
                                : parent.hovered
                                    ? window.hoverColor
                                    : "transparent"
                            border.color: parent.highlighted
                                ? window.hairlineColor
                                : "transparent"
                        }

                        onClicked: AppController.selectImage(modelData)
                        ToolTip.visible: hovered
                        ToolTip.text: modelData
                    }

                    Label {
                        anchors.centerIn: parent
                        width: parent.width - 40
                        visible: AppController.imageFiles.length === 0
                        text: window.hasFolder
                            ? "No supported images in this folder."
                            : "Open a folder containing JPEG, PNG, TIFF, or camera RAW files."
                        color: window.mutedTextColor
                        wrapMode: Text.Wrap
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 12
                    }
                }
            }
        }

        Divider {
            Layout.preferredWidth: 1
            Layout.fillHeight: true
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: window.canvasColor

            Image {
                id: preview
                anchors.fill: parent
                anchors.margins: 28
                visible: AppController.hasCurrentImage
                source: AppController.previewSource
                sourceSize: Qt.size(2048, 2048)
                asynchronous: true
                cache: false
                fillMode: Image.PreserveAspectFit
                smooth: true
                mipmap: true
            }

            BusyIndicator {
                anchors.centerIn: parent
                running: preview.status === Image.Loading
                visible: running
            }

            Column {
                anchors.centerIn: parent
                width: Math.min(parent.width - 80, 520)
                spacing: 14
                visible: !AppController.hasCurrentImage

                Rectangle {
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 62
                    height: 62
                    radius: 19
                    color: window.raisedPanelColor
                    border.color: window.hairlineColor

                    Label {
                        anchors.centerIn: parent
                        text: "＋"
                        color: window.accentColor
                        font.pixelSize: 30
                        font.weight: Font.Light
                    }
                }

                Label {
                    width: parent.width
                    text: "Open a photo folder"
                    color: window.primaryTextColor
                    font.pixelSize: 24
                    font.weight: Font.DemiBold
                    horizontalAlignment: Text.AlignHCenter
                }

                Label {
                    width: parent.width
                    text: "Greyroom edits files in place with portable sidecars. Your originals are never overwritten."
                    color: window.mutedTextColor
                    font.pixelSize: 14
                    wrapMode: Text.Wrap
                    horizontalAlignment: Text.AlignHCenter
                }

                Button {
                    anchors.horizontalCenter: parent.horizontalCenter
                    action: openFolderAction
                    highlighted: true
                }
            }

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: 34
                color: window.panelColor
                border.color: window.hairlineColor

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 12
                    anchors.rightMargin: 12

                    Label {
                        Layout.fillWidth: true
                        text: AppController.statusMessage.length > 0
                            ? AppController.statusMessage
                            : "Ready"
                        color: window.mutedTextColor
                        elide: Text.ElideRight
                        font.pixelSize: 11
                    }

                    Label {
                        visible: AppController.hasCurrentImage
                        text: "Edits autosave · Ctrl+E to export"
                        color: window.mutedTextColor
                        font.pixelSize: 11
                    }
                }
            }
        }

        Divider {
            Layout.preferredWidth: 1
            Layout.fillHeight: true
        }

        Rectangle {
            Layout.preferredWidth: 300
            Layout.fillHeight: true
            color: window.panelColor

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 18
                spacing: 14

                SectionLabel {
                    text: "EDIT"
                }

                Label {
                    Layout.fillWidth: true
                    text: AppController.hasCurrentImage
                        ? AppController.currentImageName
                        : "No photo selected"
                    color: window.primaryTextColor
                    elide: Text.ElideMiddle
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                }

                Divider {
                    Layout.fillWidth: true
                    implicitHeight: 1
                }

                RowLayout {
                    Layout.fillWidth: true

                    Label {
                        text: "Exposure"
                        color: window.primaryTextColor
                        font.pixelSize: 13
                        font.weight: Font.DemiBold
                    }

                    Item {
                        Layout.fillWidth: true
                    }

                    Label {
                        text: AppController.exposure.toFixed(1) + " EV"
                        color: window.accentColor
                        font.pixelSize: 12
                        font.family: "monospace"
                    }
                }

                Slider {
                    id: exposureSlider
                    Layout.fillWidth: true
                    from: -3.0
                    to: 3.0
                    stepSize: 0.1
                    value: AppController.exposure
                    enabled: AppController.hasCurrentImage
                    onMoved: AppController.exposure = value
                }

                RowLayout {
                    Layout.fillWidth: true

                    Label {
                        text: "-3"
                        color: window.mutedTextColor
                        font.pixelSize: 10
                    }

                    Item {
                        Layout.fillWidth: true
                    }

                    Button {
                        text: "Reset"
                        enabled: AppController.hasCurrentImage
                            && Math.abs(AppController.exposure) > 0.001
                        onClicked: AppController.exposure = 0.0
                    }

                    Item {
                        Layout.fillWidth: true
                    }

                    Label {
                        text: "+3"
                        color: window.mutedTextColor
                        font.pixelSize: 10
                    }
                }

                Label {
                    Layout.fillWidth: true
                    text: "POC exposure is applied in linearized sRGB. The future mature RAW engine will replace this renderer behind the same boundary."
                    color: window.mutedTextColor
                    wrapMode: Text.Wrap
                    font.pixelSize: 11
                }

                Divider {
                    Layout.fillWidth: true
                    implicitHeight: 1
                }

                SectionLabel {
                    text: "NON-DESTRUCTIVE"
                }

                Label {
                    Layout.fillWidth: true
                    text: AppController.hasCurrentImage
                        ? "Edits are saved to:\n"
                            + AppController.currentImageName
                            + ".greyroom.json"
                        : "Select a photo to create a portable edit sidecar."
                    color: window.mutedTextColor
                    wrapMode: Text.Wrap
                    font.pixelSize: 11
                }

                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: safetyText.implicitHeight + 22
                    radius: 8
                    color: window.raisedPanelColor
                    border.color: window.hairlineColor

                    Label {
                        id: safetyText
                        anchors.fill: parent
                        anchors.margins: 11
                        text: "✓ Original is never a write target\n✓ Existing files are never replaced\n✓ Preview and export share one recipe\n✓ Export is written atomically"
                        color: window.mutedTextColor
                        lineHeight: 1.35
                        font.pixelSize: 11
                    }
                }

                Item {
                    Layout.fillHeight: true
                }

                Button {
                    Layout.fillWidth: true
                    action: exportAction
                    highlighted: true
                }

                Label {
                    Layout.fillWidth: true
                    text: "POC supports one adjustment. This is not yet a production RAW developer."
                    color: window.mutedTextColor
                    wrapMode: Text.Wrap
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 10
                }
            }
        }
    }
}
