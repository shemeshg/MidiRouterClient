#include "BalData.h"
#include <QDesktopServices>




BalData::BalData(QObject *parent)
    : BalDataStorePrivate{parent}
{



QObject::connect(msc,&MidiServerClass::requestedServerStop, [=](){
    stopServer();
    emit requestedServerStop();
});
}

void BalData::openCashFolder(){
    QDesktopServices::openUrl(QUrl::fromLocalFile(QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)));
}

void BalData::queryRemoteMidiPorts(QString serverName, QString serverPort, const QJSValue &callback)
{


    remoteMcc->start(serverName, serverPort.toInt());

    QJSValue cbCopy(callback);

    QJsonObject s;

    s["serverStatus"] = remoteMcc->midiClientConnection->serverStatusText();
    QJsonArray ary;

    if (remoteMcc->midiClientConnection->serverStatus() == MidiClientConnection::ServerStatus::RUNNING ){
         ary =  getListToJsonAry(remoteMcc->midiClientConnection->userDataConfig()->connectedInPorts());
    }
    s["inPorts"] = ary;
    cbCopy.call(QJSValueList{qjsEngine(this)->toScriptValue(s)});

}




void BalData::startClient()
{
    if (isClientConnectLocal()) {
        startClient("localhost", reqServerPortNumber());
    } else {
        startClient(clientServerName(), clientPortNumber());
    }
}

void BalData::onApplicationStarted()
{
    qDebug() << "Application staarted";
    if (isAutoStartServer()) {
        qDebug() << "Auto start server";
        startServer(reqServerPortNumber());
    }
    if (isAutoConnectClient()) {
        startClient();
    }
}
void BalData::updateServerStatus()
{
    m_serverPort = msc->getPort();
    m_isServerRunning = msc->getServerIsRunning();
    emit serverPortChanged();
    emit isServerRunningChanged();
}

void BalData::applyConfig(const QJSValue &callback)
{
    applyConfigEngine(callback, qjsEngine(this) );
}

void BalData::applyConfigEngine(const QJSValue &callback, QJSEngine *engine )
{
    if (midiClientConnection()->serverStatus() != MidiClientConnectionPrivate::ServerStatus::RUNNING){
        qDebug()<<"Not connected";
        return;
    }
    auto json = mcc->midiClientConnection->userDataConfig()->genJson();

    QJsonDocument jsonDoc(json);
    QString s=jsonDoc.toJson(QJsonDocument::Compact);


    mcc->invokeMethod("wcuserdata", "applyConfig", {s}, true, callback, engine);

}

void BalData::uploadJson(QString filePath, const QJSValue &callback){
    uploadJsonEngine(filePath, callback, qjsEngine(this) );
}
void BalData::uploadJsonEngine(QString filePath, const QJSValue &callback, QJSEngine *engine )
{
    mcc->midiClientConnection->userDataConfig()->setCriticalErrorMsg("");

    QString localPath;
    if (filePath.startsWith("file://"))
        localPath = QUrl(filePath).toLocalFile();
    else
        localPath = filePath;

    QFile file(localPath);
    if (file.exists()) {
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QString fileContent;
            QTextStream stream(&file);
            fileContent = stream.readAll();
            file.close();
            mcc->invokeMethod("wcuserdata", "applyConfig", {fileContent}, true, callback, engine);
        }
    }
}

void BalData::quitServerEngine(const QJSValue &callback, QJSEngine *engine)
{
    if (midiClientConnection()->serverStatus() != MidiClientConnectionPrivate::ServerStatus::RUNNING){
        qDebug()<<"Not connected";
        return;
    }

    mcc->invokeMethod("wcuserdata", "applicationQuit", {}, true, callback, engine);
}


void BalData::startServer(int portNumber)
{
    msc->start(portNumber);
    updateServerStatus();
    if (isServerRunning()) {
        saveReqServerPortNumber(serverPort());
    }
}

void BalData::stopServer()
{
    msc->stop();
    updateServerStatus();
}

void BalData::startClient(const QString &serverName, int portNumber)
{
    mcc->start(serverName, portNumber);
}

void BalData::stopClient()
{
    mcc->stop();
}

void BalData::getPortNumber(const QString &midiPortName, const QJSValue &callback){
    mcc->invokeMethod("wcmidiout", "getPortNumber", {midiPortName}, true, callback, qjsEngine(this));
}

void BalData::setNonRegisteredParameterInt(int portNumber, int parameter, int data, QStringList channels, const QJSValue &callback)
{
    QJsonArray a = {portNumber, parameter, data};
    QJsonArray b = QJsonArray::fromStringList( channels);
    if (!channels.isEmpty()){
        a.append(b);
    }
    mcc->invokeMethod("wcmidiout", "setNonRegisteredParameterInt", a, false, callback, qjsEngine(this));
}

void BalData::sendControlChange(int portNumber, int controller, int value, QStringList channels, const QJSValue &callback)
{
    QJsonArray a = {portNumber, controller, value};
    QJsonArray b = QJsonArray::fromStringList( channels);
    if (!channels.isEmpty()){
        a.append(b);
    }

    mcc->invokeMethod("wcmidiout", "sendControlChange", a, false, callback, qjsEngine(this));
}

void BalData::sendProgramChange(int portNumber, int program, QStringList channels, const QJSValue &callback)
{
    QJsonArray a = {portNumber, program};
    QJsonArray b = QJsonArray::fromStringList( channels);
    if (!channels.isEmpty()){
        a.append(b);
    }
    mcc->invokeMethod("wcmidiout", "sendProgramChange", a, false, callback, qjsEngine(this));
}


void BalData::sendUserControl(const QString &outputPortnName,
                              const QStringList &channelIds,
                              const bool isShowDropdown,
                              const QStringList &ddItems,
                              const int inputVal,
                              const int eventType,
                              const int ccOrnrpnControl,
                              const QJSValue &callback)
{
    QJsonArray params = {};
    params.append(outputPortnName);
    params.append(QJsonArray::fromStringList( channelIds));
    params.append(isShowDropdown);
    params.append(QJsonArray::fromStringList( ddItems));
    params.append(inputVal);
    params.append(eventType);
    params.append(ccOrnrpnControl);


    mcc->invokeMethod("wcuserdata", "sendUserControl", params, false, callback, qjsEngine(this));
}

void BalData::testDummyDelete(const QJSValue &callback)
{
    mcc->invokeMethod("wcmidiout", "getPortCount", {}, true, callback, qjsEngine(this));
}
