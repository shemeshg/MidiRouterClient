#include "BalDataStorePrivate.h" 

BalDataStorePrivate::BalDataStorePrivate(QObject *parent)
    : BalDataPrivate{parent}
{
/*[[[cog
import cog
from BalDataPrivate import localStore


cog.outl(localStore.getLclStorCntr(),
        dedent=True, trimblanklines=True)

]]] */
loadX();
loadY();
loadWidth();
loadHeight();
loadReqServerPortNumber();
loadClientServerName();
loadIsClientConnectLocal();
loadIsAutoStartServer();
loadClientPortNumber();
loadIsAutoConnectClient();
loadIsSaveConfigOnServer();
loadDefaultFontSize();
loadDefaultHeaderTabSelected();
loadConnBookmarksList();

//[[[end]]]
}


/*[[[cog
import cog
from BalDataPrivate import localStore


cog.outl(localStore.getLclStorCpp(),
        dedent=True, trimblanklines=True)

]]] */
void BalDataStorePrivate::loadX()
{
    int s = settings.value("x", 100).toInt();
    setX(s);
}

void BalDataStorePrivate::saveX(const int s)
{
    settings.setValue("x", s);
    loadX();
}
void BalDataStorePrivate::loadY()
{
    int s = settings.value("y", 100).toInt();
    setY(s);
}

void BalDataStorePrivate::saveY(const int s)
{
    settings.setValue("y", s);
    loadY();
}
void BalDataStorePrivate::loadWidth()
{
    int s = settings.value("width", 800).toInt();
    setWidth(s);
}

void BalDataStorePrivate::saveWidth(const int s)
{
    settings.setValue("width", s);
    loadWidth();
}
void BalDataStorePrivate::loadHeight()
{
    int s = settings.value("height", 500).toInt();
    setHeight(s);
}

void BalDataStorePrivate::saveHeight(const int s)
{
    settings.setValue("height", s);
    loadHeight();
}
void BalDataStorePrivate::loadReqServerPortNumber()
{
    int s = settings.value("reqServerPortNumber", 0).toInt();
    setReqServerPortNumber(s);
}

void BalDataStorePrivate::saveReqServerPortNumber(const int s)
{
    settings.setValue("reqServerPortNumber", s);
    loadReqServerPortNumber();
}
void BalDataStorePrivate::loadClientServerName()
{
    QString s = settings.value("clientServerName", "localhost").toString();
    setClientServerName(s);
}

void BalDataStorePrivate::saveClientServerName(const QString s)
{
    settings.setValue("clientServerName", s);
    loadClientServerName();
}
void BalDataStorePrivate::loadIsClientConnectLocal()
{
    bool s = settings.value("isClientConnectLocal", true).toBool();
    setIsClientConnectLocal(s);
}

void BalDataStorePrivate::saveIsClientConnectLocal(const bool s)
{
    settings.setValue("isClientConnectLocal", s);
    loadIsClientConnectLocal();
}
void BalDataStorePrivate::loadIsAutoStartServer()
{
    bool s = settings.value("isAutoStartServer", true).toBool();
    setIsAutoStartServer(s);
}

void BalDataStorePrivate::saveIsAutoStartServer(const bool s)
{
    settings.setValue("isAutoStartServer", s);
    loadIsAutoStartServer();
}
void BalDataStorePrivate::loadClientPortNumber()
{
    int s = settings.value("clientPortNumber", 12345).toInt();
    setClientPortNumber(s);
}

void BalDataStorePrivate::saveClientPortNumber(const int s)
{
    settings.setValue("clientPortNumber", s);
    loadClientPortNumber();
}
void BalDataStorePrivate::loadIsAutoConnectClient()
{
    bool s = settings.value("isAutoConnectClient", true).toBool();
    setIsAutoConnectClient(s);
}

void BalDataStorePrivate::saveIsAutoConnectClient(const bool s)
{
    settings.setValue("isAutoConnectClient", s);
    loadIsAutoConnectClient();
}
void BalDataStorePrivate::loadIsSaveConfigOnServer()
{
    bool s = settings.value("isSaveConfigOnServer", true).toBool();
    setIsSaveConfigOnServer(s);
}

void BalDataStorePrivate::saveIsSaveConfigOnServer(const bool s)
{
    settings.setValue("isSaveConfigOnServer", s);
    loadIsSaveConfigOnServer();
}
void BalDataStorePrivate::loadDefaultFontSize()
{
    QString s = settings.value("defaultFontSize", "").toString();
    setDefaultFontSize(s);
}

void BalDataStorePrivate::saveDefaultFontSize(const QString s)
{
    settings.setValue("defaultFontSize", s);
    loadDefaultFontSize();
}
void BalDataStorePrivate::loadDefaultHeaderTabSelected()
{
    QString s = settings.value("defaultHeaderTabSelected", "").toString();
    setDefaultHeaderTabSelected(s);
}

void BalDataStorePrivate::saveDefaultHeaderTabSelected(const QString s)
{
    settings.setValue("defaultHeaderTabSelected", s);
    loadDefaultHeaderTabSelected();
}
void BalDataStorePrivate::loadConnBookmarksList()
{
    QString s = settings.value("connBookmarksList", "[]").toString();
    setConnBookmarksList(s);
}

void BalDataStorePrivate::saveConnBookmarksList(const QString s)
{
    settings.setValue("connBookmarksList", s);
    loadConnBookmarksList();
}

//[[[end]]]