/*
 * CmdReceiverZ21Wlan.h
 *
 *  Created on: 18.08.2016
 *      Author: sven
 */

#ifndef CMDRECEIVERZ21WLAN_H_
#define CMDRECEIVERZ21WLAN_H_

#include "CmdSenderBase.h"
#include "Z21Format.h"
#include <WiFiClient.h>
#include <WiFiUdp.h>



class CmdReceiverZ21Wlan:  public Z21Format {
public:
	CmdReceiverZ21Wlan(Controller* c, String ip);
	virtual int loop();
	virtual ~CmdReceiverZ21Wlan();
/*	void requestTurnoutInfo(int addr);
	void requestLocoInfo(int addr);
	void enableBroadcasts();*/
	virtual void sendSetTurnout(String id, String status);
    virtual void sendSetSensor(uint16_t id, uint8_t status);
	virtual void sendDCCSpeed(int id, LocData* d);
	virtual void sendDCCFun(int id, LocData* d,  unsigned int changedBit);
	bool udpSetup = false;
	virtual void notifyEmergencyStop(int source, boolean enabled) override;

private:
	WiFiUDP* udp = nullptr;
	unsigned int localPort = 21105;
//	unsigned char packetcfg12[30];
//	unsigned char packetcfg16[30];
	unsigned long timeout = 1;
	unsigned long timeouts = 0;
	IPAddress* z21Server;
	void doReceive();
	void resetTimeout();
	bool isIdle();
	void sendHousekeepingRequest();

//	void sendLanGetSerialNumber();
//	void sendCfg16Request();
	void sendGetBroadcastFlags();
	virtual void send();


	long int lastTime = 0;
	static const unsigned int emergencyStopTimeout = 1000;

	// Abfragetakt im Fahrbetrieb (wie bisher)
	static const unsigned int cmdSendTime = 100;
	// Abfragetakt im Stand: Es werden nur Loks abgefragt und keine faehrt.
	// Dann ist der Wachhund (emergencyStopTimeout) nicht noetig und es wird
	// deutlich seltener gefragt.
	static const unsigned int idleSendTime = 500;
	// Die Broadcast-Flags liegen nur im RAM der Zentrale (Neustart der Zentrale!)
	// und werden deshalb regelmaessig erneuert ...
	static const unsigned int broadcastRefreshTime = 10000;
	// ... und die Einstellungen der Zentrale (Weichen-Offset) gelegentlich neu gelesen.
	static const unsigned int cfgRefreshTime = 60000;
	// Solange die Firmware-Version unbekannt ist, wird sie alle 5 s neu angefragt.
	static const unsigned int firmwareRetryTime = 5000;
	unsigned long nextBroadcast = 0;
	unsigned long nextCfg = 0;
	unsigned long nextFirmware = 0;
	bool idle = false;
	const int firstLoopStatus = -1;
	int loopStatus = firstLoopStatus;
};

#endif /* CMDRECEIVERZ21WLAN_H_ */
