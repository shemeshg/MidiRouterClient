#pragma once
#include <QSettings>
#include "BalDataPrivate.h"

class BalDataStorePrivate : public BalDataPrivate
{
    Q_OBJECT
    QML_ELEMENT
public:
    explicit BalDataStorePrivate(QObject *parent = nullptr);   
public slots:
/*[[[cog
import cog
from BalDataPrivate import localStore


cog.outl(localStore.getLclStorHdrPub(),
        dedent=True, trimblanklines=True)

]]] */
void saveX(const int X);
void saveY(const int Y);
void saveWidth(const int Width);
void saveHeight(const int Height);
void saveReqServerPortNumber(const int ReqServerPortNumber);
void saveClientServerName(const QString ClientServerName);
void saveIsClientConnectLocal(const bool IsClientConnectLocal);
void saveIsAutoStartServer(const bool IsAutoStartServer);
void saveClientPortNumber(const int ClientPortNumber);
void saveIsAutoConnectClient(const bool IsAutoConnectClient);
void saveIsSaveConfigOnServer(const bool IsSaveConfigOnServer);
void saveDefaultFontSize(const QString DefaultFontSize);
void saveDefaultHeaderTabSelected(const QString DefaultHeaderTabSelected);
void saveConnBookmarksList(const QString ConnBookmarksList);

//[[[end]]]

/*[[[cog
import cog
from BalDataPrivate import localStore


cog.outl(localStore.getLclStorHdrPrv(),
        dedent=True, trimblanklines=True)

]]] */
void loadX();
void loadY();
void loadWidth();
void loadHeight();
void loadReqServerPortNumber();
void loadClientServerName();
void loadIsClientConnectLocal();
void loadIsAutoStartServer();
void loadClientPortNumber();
void loadIsAutoConnectClient();
void loadIsSaveConfigOnServer();
void loadDefaultFontSize();
void loadDefaultHeaderTabSelected();
void loadConnBookmarksList();

//[[[end]]]

protected:
   #ifdef Q_OS_WIN
    QSettings settings{QSettings::IniFormat, QSettings::UserScope,"shemeshg", "MidiRouterClient"};
   #else
    QSettings settings{"shemeshg", "MidiRouterClient"};
   #endif




};