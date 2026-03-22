import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Qt.labs.qmlmodels
import ru.qml.threadedserver
import ru.qml.servertablemodel

ApplicationWindow {
    visible: true
    width: 640
    height: 480
    title: qsTr("QML Server")

    ServerTableModel {
        id: clientsModel
    }

    ServerTableModel {
        id: messagesModel
    }

    ThreadedServer {
        id: server
        onSetHeaderForClientsTable: function(strList) {
            clientsModel.setHeader(strList);
        }
        onAddOrChangeRowForClientsTable: function(strList) {
            clientsModel.addOrChangeRow(strList);
        }
        onSetHeaderForMessagesTable: function(strList) {
            messagesModel.setHeader(strList);
        }
        onAddRowForMessagesTable: function(strList) {
            messagesModel.addRow(strList);
        }
        onLog: function(str) {
            logText.insert(logText.length, str + "\n");
        }
    }

    ColumnLayout {
        anchors.fill: parent
        RowLayout {
            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                HorizontalHeaderView {
                    id: horizontalClientsHeader
                    anchors.left: clientsTableView.left
                    anchors.top: parent.top
                    syncView: clientsTableView
                    clip: true
                }

                VerticalHeaderView {
                    id: verticalClientsHeader
                    anchors.top: clientsTableView.top
                    anchors.left: parent.left
                    syncView: clientsTableView
                    clip: true
                }

                TableView {
                    id: clientsTableView
                    anchors.left: verticalClientsHeader.right
                    anchors.top: horizontalClientsHeader.bottom
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    clip: true

                    columnSpacing: 1
                    rowSpacing: 1

                    model: clientsModel

                    delegate: Rectangle {
                        implicitWidth: 100
                        implicitHeight: 20
                        color: palette.base
                        Label {
                            anchors.fill: parent
                            text: display
                            clip: true
                        }
                    }
                }
            }

            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                HorizontalHeaderView {
                    id: horizontalMessagesHeader
                    anchors.left: messagesTableView.left
                    anchors.top: parent.top
                    syncView: messagesTableView
                    clip: true
                }

                VerticalHeaderView {
                    id: verticalMessagesHeader
                    anchors.top: messagesTableView.top
                    anchors.left: parent.left
                    syncView: messagesTableView
                    clip: true
                }

                TableView {
                    id: messagesTableView
                    anchors.left: verticalMessagesHeader.right
                    anchors.top: horizontalMessagesHeader.bottom
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    clip: true

                    columnSpacing: 1
                    rowSpacing: 1

                    model: messagesModel

                    delegate: Rectangle {
                        implicitWidth: 100
                        implicitHeight: 20
                        color: palette.base
                        Label {
                            anchors.fill: parent
                            text: display
                            clip: true
                        }
                    }
                }
            }
        }

        RowLayout {
            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                ScrollView {
                    anchors.fill: parent
                    TextArea {
                        id: logText
                        readOnly: true
                        font.pointSize: 12
                    }
                }
            }

            Item {
                Layout.preferredWidth: btn.width
                Layout.fillHeight: true

                Button {
                    text: "Start Clients"
                    anchors.bottom: btn.top
                    onClicked: {
                        server.startClients();
                    }
                }
                Button {
                    id: btn
                    text: "Stop Clients"
                    anchors.bottom: parent.bottom
                    onClicked: {
                        server.stopClients();
                    }
                }
            }
        }
    }
}
