#include "ParsedArguments.h"
#include "BalData.h"
#include "quithelper.h"


#include <csignal>
void handleSigInt(int sig) {
    std::signal(sig, SIG_DFL);
    QCoreApplication::quit();
}



void ParsedArguments::parseArgumentsMain(int argc, char *argv[]) {
    QCoreApplication tempApp(argc, argv);

    QCommandLineParser parser;
    parser.addHelpOption();

    QCommandLineOption headlessOption(
        QStringList() << "headless",
        "Run in headless mode on the specified port by the gui.\n"
        "  --config-file  <path>    Full path to config file.\n"
        "  --server-port  <path>    serevr port."
        ,
        ""
        );

    QString applyDesc = "Apply a preset (local or remote).\n"
                        "  --address <address>      Remote address (ip:port).\n"
                        "  --preset-name <preset>   Preset name (regex) to apply, use \"\" to list presets ";
    QCommandLineOption applyOption(
        QStringList() << "apply",
        applyDesc
        );

    QCommandLineOption addressOption(
        QStringList() << "address",
        "    Remote address in the form ip:port.",
        "address"
        );
    addressOption.setFlags(QCommandLineOption::HiddenFromHelp);

    QCommandLineOption presetNameOption(
        QStringList() << "preset-name",
        "    Preset name to apply.",
        "preset"
        );
    presetNameOption.setFlags(QCommandLineOption::HiddenFromHelp);

    QCommandLineOption configFileOption(
        QStringList() << "config-file",
        "    headless option to config file.",
        "config file"
        );
    configFileOption.setFlags(QCommandLineOption::HiddenFromHelp);

    QCommandLineOption serverPortOption(
        QStringList() << "server-port",
        "    server-port.",
        "port"
        );
    serverPortOption.setFlags(QCommandLineOption::HiddenFromHelp);

    QString loadConfigDesc = "upload config (local or remote).\n"
                        "  --config-file  <path>    Full path to config file.\n"
                        "  --address <address>      Remote address (ip:port).\n";
    QCommandLineOption loadConfigOption(
        QStringList() << "upload-config",
        loadConfigDesc
        );

    QString saveConfigDesc = "download config (local or remote).\n"
                             "  --config-file  <path>    Full path to config file.\n"
                             "  --address <address>      Remote address (ip:port).\n";
    QCommandLineOption saveConfigOption(
        QStringList() << "download-config",
        saveConfigDesc
        );

    QString quitDesc = "Quit server (local or remote).\n"
                        "  --address <address>      Remote address (ip:port).\n";
    QCommandLineOption quitOption(
        QStringList() << "quit",
        quitDesc
        );

    parser.addOption(headlessOption);
    parser.addOption(applyOption);
    parser.addOption(addressOption);
    parser.addOption(presetNameOption);
    parser.addOption(configFileOption);
    parser.addOption(serverPortOption);
    parser.addOption(loadConfigOption);
    parser.addOption(saveConfigOption);
    parser.addOption(quitOption);

    parser.process(tempApp);

    if (parser.isSet(configFileOption)) {
        noneDefaultServerConfigFile = parser.value(configFileOption);
    }

    if (parser.isSet(headlessOption)) {
        mode = RunMode::Headless;
        if (parser.isSet(configFileOption)) {
            isNoneDefaultServerConfigFile = true;
        }

        if (parser.isSet(serverPortOption)) {
            isCustomServerPort = true;
            customServerPort = parser.value(serverPortOption).toInt();
        }
    } else if (parser.isSet(applyOption)) {
        mode = RunMode::ApplyDefaultPreset;
        if (parser.isSet(presetNameOption)) {
            isRegexPresetName = true;

            regexPresetName = parser.value(presetNameOption);
        }
    }



    if (parser.isSet(addressOption)) {
        isRemoteAddress = true;
        QString addr = parser.value(addressOption);
        if (isValidAddress(addr)){
            const QStringList parts = addr.split(':');
            serverName = parts[0];
            portNumber = parts[1].toInt();

        } else {
            hasError = true;
            errorMessage = QString("Invalid address format: '%1'. Expected ip:port").arg(addr);
            return;
        }
    }

    if (parser.isSet(quitOption)) {
        mode = RunMode::ApplyDefaultPreset;
        isQuit = true;
    }

    if (parser.isSet(loadConfigOption)) {
        mode = RunMode::ApplyDefaultPreset;
        isLoadConfig = true;
    }

    if (parser.isSet(saveConfigOption)) {
        mode = RunMode::ApplyDefaultPreset;
        isSaveConfig = true;
    }
}

int ParsedArguments::runHeadless(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    BalData bl;
    if (isNoneDefaultServerConfigFile){
        bl.setServerConfigFilePath(noneDefaultServerConfigFile);
    }
    qDebug()<<"Server confg file"<< bl.getServerConfigFilePath();
    int portNumber = 0;
    if (isCustomServerPort){
        portNumber = customServerPort;
    } else {
        portNumber = bl.reqServerPortNumber();
    }

    bl.startServer(portNumber);
    qDebug()<<"Port"<<portNumber;
    if (!bl.isServerRunning()){
        qDebug()<<"Could not start server, is port already used?";
        return 1;
    }


    std::signal(SIGINT, handleSigInt);  //for ^c
    std::signal(SIGTERM, handleSigInt); //for systemd

    QObject::connect(&bl,&BalData::requestedServerStop, [=](){
        QCoreApplication::quit();
    });

    return app.exec();
}

int ParsedArguments::runApplyDefaultPreset(int argc, char *argv[]){
    QCoreApplication app(argc, argv);
    if (hasError){
        qDebug()<<errorMessage;
        return 1;
    }
    BalData bl;

    if (isRemoteAddress){
        bl.startClient(serverName,portNumber);
    } else {
        bl.startClient();
    }
    if (bl.midiClientConnection()->serverStatus() != MidiClientConnection::ServerStatus::RUNNING){
        return 1;
    }


    QJSEngine engine;

    QuitHelper quitHelper;
    QJSValue myLibVal = engine.newQObject(&quitHelper);


    engine.globalObject().setProperty(
        "QuitHelper",
        engine.newQObject(&quitHelper)
        );

    QJSValue callback = engine.evaluate(
        "(function(result) { QuitHelper.quit(); })"
        );
    if (isQuit) {
        bl.quitServerEngine(callback, &engine);
        return app.exec();
    }
    if (isLoadConfig){
        QFile file(noneDefaultServerConfigFile);
        if (file.exists()) {
            bl.uploadJsonEngine(noneDefaultServerConfigFile, callback, &engine);
            return app.exec();
        } else {
            qDebug()<<"--config-file Not found"<<noneDefaultServerConfigFile;
            return 1;
        }
    }

    if (isSaveConfig){
        QFile file(noneDefaultServerConfigFile);


        if (file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        {
            QJsonDocument doc(bl.midiClientConnection()->userDataConfig()->genJson());
            file.write(doc.toJson(QJsonDocument::Indented)); // or Compact
            file.close();
        }
        else
        {
            qWarning() << "Failed to open file:" << file.errorString();
        }


        return 0;
    }

    if (isRegexPresetName){

        if (!bl.midiClientConnection()->userDataConfig()->activatePresetByRegex(regexPresetName) || regexPresetName.isEmpty()){
            qDebug()<<"Coudnot find preset for regex"<<regexPresetName;


            QStringList names;
            for (auto *p : bl.midiClientConnection()->userDataConfig()->midiRoutePresets())
                names << p->name();

            qDebug()<<"Presets: "<<names;


            return 1;

        }
    }

    quitHelper.onApplyFinished = [&](){
        qDebug()<<"Connected inputs: "<<bl.midiClientConnection()->userDataConfig()->connectedInPorts();
    };

    qDebug()<<"Apply preset"<<bl.midiClientConnection()->userDataConfig()->activePreset()->name();
    bl.applyConfigEngine(callback, &engine);


    return app.exec();
}

bool ParsedArguments::isValidAddress(const QString &addr)
{
    const QStringList parts = addr.split(':');
    if (parts.size() != 2)
        return false;

    const QString host = parts[0];
    const QString portStr = parts[1];

    // Validate port
    bool ok = false;
    int port = portStr.toInt(&ok);
    if (!ok || port < 1 || port > 65535)
        return false;

    // Try IP first
    QHostAddress ip;
    if (ip.setAddress(host))
        return true;

    // Try hostname
    QHostInfo info = QHostInfo::fromName(host);
    return (info.error() == QHostInfo::NoError);
}

