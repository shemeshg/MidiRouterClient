#pragma once
#include "BalDataStorePrivate.h"
#include "RtMidiRouterLib/MidiClientClass.h"
#include "RtMidiRouterLib/MidiServerClass.h"
#include "config.h"

#include <QFutureWatcher>
#include <QtConcurrent>



class BalData : public BalDataStorePrivate

{
    Q_OBJECT
    Q_PROPERTY(MidiClientConnection *midiClientConnection READ midiClientConnection CONSTANT)
    QML_ELEMENT
public:
    explicit BalData(QObject *parent = nullptr);

    void startClient(const QString &serverName, int portNumber);

    const QString getServerConfigFilePath(){
        return msc->getConfigFilePath();
    }

    void setServerConfigFilePath(const QString &s){
        msc->setConfigFilePath(s);
    }

public slots:
    QString qtVer() {
        return "App:" + QString(PROJECT_VER) + " qt:" + qVersion();
    }

    void openCashFolder();

    void queryRemoteMidiPorts(QString serverName, QString serverPort, const QJSValue &callback);
   


void onApplicationStarted();
void startServer(int portNumber);
void stopServer();

void setAsyncServerStatusAndText(MidiClientConnection::ServerStatus serverStatus,
                                 const QJSValue &callback)
{
    makeAsync<bool>(callback, [=]() {
        mcc->midiClientConnection->setServerStatusAndText(serverStatus);
        return true;
    });
}

void stopClient();
void testDummyDelete(const QJSValue &callback);
void applyConfig(const QJSValue &callback);
void applyConfigEngine(const QJSValue &callback, QJSEngine *engine);
void quitServerEngine(const QJSValue &callback, QJSEngine *engine);
void uploadJson(QString filePath, const QJSValue &callback);
void uploadJsonEngine(QString filePath, const QJSValue &callback,QJSEngine *engine);
void getPortNumber(const QString &midiPortName, const QJSValue &callback);
void setNonRegisteredParameterInt( int portNumber,int parameter,int data,QStringList channels,const QJSValue &callback);
void sendControlChange( int portNumber,int controller,int value,QStringList channels,const QJSValue &callback);
void sendProgramChange( int portNumber,int program,QStringList channels,const QJSValue &callback);
void sendUserControl(const QString &outputPortnName,
                     const QStringList &channelIds,
                     const bool isShowDropdown,
                     const QStringList &ddItems,
                     const int inputVal,
                     const int eventType,
                     const int ccOrnrpnControl,
                     const QJSValue &callback);

MidiClientConnection *midiClientConnection() { return mcc->midiClientConnection; }

void startClient();

signals:
    void requestedServerStop();

private:






MidiServerClass *msc= new MidiServerClass(this);
MidiClientClass *mcc = new MidiClientClass(this);
MidiClientClass *remoteMcc = new MidiClientClass(this);

void updateServerStatus();


QJsonArray getListToJsonAry(const QStringList &sl)
{
    QJsonArray ary;
    for (const auto &itm: sl){
        ary.append(itm);
    }
    return ary;
}

template<typename T>
void makeAsync(const QJSValue &callback, std::function<T()> func)
{
    auto *watcher = new QFutureWatcher<T>(this);
    QObject::connect(watcher, &QFutureWatcher<T>::finished, this, [this, watcher, callback]() {
        T returnValue = watcher->result();
        QJSValue cbCopy(callback);
        QJSEngine *engine = qjsEngine(this);
        cbCopy.call(QJSValueList{engine->toScriptValue(returnValue)});
        watcher->deleteLater();
    });
    watcher->setFuture(QtConcurrent::run([=]() { return func(); }));
}

};
