// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts

ApplicationWindow {
    id: window

    readonly property color canvasColor: "#111311"
    readonly property color panelColor: "#181b18"
    readonly property color raisedPanelColor: "#202420"
    readonly property color hairlineColor: "#2b302b"
    readonly property color primaryTextColor: "#eef1ec"
    readonly property color mutedTextColor: "#92998f"
    readonly property color accentColor: "#d4ff72"
    readonly property bool hasCurrentFolder:
        AppController.currentFolder.length > 0

    width: 1360
    height: 860
    minimumWidth: 980
    minimumHeight: 640
    visible: true
    title: "Greyroom"
    color: canvasColor

    FolderDialog {
        id: folderDialog
        title: "Open a photo folder"
        onAccepted: AppController.openFolder(selectedFolder)
    }

    Action {
        id: openFolderAction
        text: "Open folder…"
        onTriggered: folderDialog.open()
    }

    component Divider: Rectangle {
        color: window.hairlineColor
    }

    component SectionLabel: Label {
        color: window.mutedTextColor
        font.pixelSize: 11
        font.weight: Font.DemiBold
        font.letterSpacing: 1.1
    }

    header: ToolBar {
        implicitHeight: 54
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

            Label {
                text: "v" + AppController.version
                color: window.mutedTextColor
                font.pixelSize: 11
            }

            Item {
                Layout.fillWidth: true
            }

            Label {
                text: window.hasCurrentFolder
                    ? AppController.currentFolder
                    : "No folder open"
                color: window.mutedTextColor
                elide: Text.ElideMiddle
                horizontalAlignment: Text.AlignRight
                Layout.maximumWidth: 440
                Layout.fillWidth: true
            }

            Button {
                action: openFolderAction
                highlighted: true

                contentItem: Label {
                    text: openFolderAction.text
                    color: "#151811"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.weight: Font.DemiBold
                }

                background: Rectangle {
                    radius: 7
                    color: parent.down ? "#b9df64" : window.accentColor
                }
            }

            Button {
                text: "Export"
                enabled: false
            }
        }
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.preferredWidth: 220
            Layout.fillHeight: true
            color: window.panelColor

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 14

                SectionLabel {
                    text: "LIBRARY"
                }

                Button {
                    Layout.fillWidth: true
                    action: openFolderAction
                }

                Divider {
                    Layout.fillWidth: true
                    implicitHeight: 1
                }

                SectionLabel {
                    text: "CURRENT LOCATION"
                }

                Label {
                    Layout.fillWidth: true
                    text: window.hasCurrentFolder
                        ? AppController.currentFolder
                        : "Choose a folder containing photos."
                    color: window.mutedTextColor
                    wrapMode: Text.Wrap
                    font.pixelSize: 12
                }

                Item {
                    Layout.fillHeight: true
                }

                Label {
                    text: "Local only · Originals untouched"
                    color: window.mutedTextColor
                    font.pixelSize: 11
                }
            }
        }

        Divider {
            Layout.preferredWidth: 1
            Layout.fillHeight: true
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: window.canvasColor

                Column {
                    anchors.centerIn: parent
                    width: Math.min(parent.width - 80, 520)
                    spacing: 14

                    Rectangle {
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: 58
                        height: 58
                        radius: 18
                        color: window.raisedPanelColor
                        border.color: window.hairlineColor

                        Label {
                            anchors.centerIn: parent
                            text: "＋"
                            color: window.accentColor
                            font.pixelSize: 28
                            font.weight: Font.Light
                        }
                    }

                    Label {
                        width: parent.width
                        text: window.hasCurrentFolder
                            ? "Folder selected"
                            : "Start with a folder"
                        color: window.primaryTextColor
                        font.pixelSize: 24
                        font.weight: Font.DemiBold
                        horizontalAlignment: Text.AlignHCenter
                    }

                    Label {
                        width: parent.width
                        text: window.hasCurrentFolder
                            ? "The application shell is ready. Thumbnail indexing is the next vertical slice."
                            : "Greyroom will browse photos in place—no importing, copying, or cloud account."
                        color: window.mutedTextColor
                        font.pixelSize: 14
                        wrapMode: Text.Wrap
                        horizontalAlignment: Text.AlignHCenter
                    }
                }
            }

            Divider {
                Layout.fillWidth: true
                Layout.preferredHeight: 1
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 112
                color: window.panelColor

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 16

                    Label {
                        text: "Filmstrip"
                        color: window.mutedTextColor
                    }

                    Item {
                        Layout.fillWidth: true
                    }

                    Label {
                        text: "No photos indexed"
                        color: window.mutedTextColor
                    }
                }
            }
        }

        Divider {
            Layout.preferredWidth: 1
            Layout.fillHeight: true
        }

        Rectangle {
            Layout.preferredWidth: 286
            Layout.fillHeight: true
            color: window.panelColor

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 14

                SectionLabel {
                    text: "EDIT"
                }

                Label {
                    text: "No photo selected"
                    color: window.primaryTextColor
                    font.pixelSize: 16
                    font.weight: Font.DemiBold
                }

                Label {
                    Layout.fillWidth: true
                    text: "Exposure, tone, color, crop, and history will appear here after the processing-engine seam is validated."
                    color: window.mutedTextColor
                    wrapMode: Text.Wrap
                    font.pixelSize: 12
                }

                Divider {
                    Layout.fillWidth: true
                    implicitHeight: 1
                }

                SectionLabel {
                    text: "FOUNDATION STATUS"
                }

                Repeater {
                    model: [
                        "Qt Quick application shell",
                        "Folder picker",
                        "Non-destructive product rules",
                        "Documented delivery process"
                    ]

                    RowLayout {
                        required property string modelData
                        spacing: 8

                        Rectangle {
                            width: 7
                            height: 7
                            radius: 4
                            color: window.accentColor
                        }

                        Label {
                            text: modelData
                            color: window.mutedTextColor
                            font.pixelSize: 12
                        }
                    }
                }

                Item {
                    Layout.fillHeight: true
                }

                Label {
                    text: "Phase 0 · Product kernel"
                    color: window.mutedTextColor
                    font.pixelSize: 11
                }
            }
        }
    }
}
