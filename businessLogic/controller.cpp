#include "controller.h"

#include <chrono>
#include <thread>

#include "mainwindow.h"
#include "settings.h"
#include "model.h"

#define SIXTH_COMMAND_LENGTH 5
#define S_COMMAND_LENGTH 2

Controller::Controller(MainWindow* pView) : pumpControllerView{ pView } {
	pumpControllerModel = std::make_shared<PumpControllerModel>();
	settings = std::make_unique<Settings>(pumpControllerModel, pView);
	pSerialPort = std::make_unique<QSerialPort>();
	log = std::make_unique<csvLog>();
	settings->loadWorkspace();
}
double Controller::getStartValue(int index) {
	return pumpControllerModel->getValue(index);
}
bool Controller::serialPortInitialization(const QString& selectedDevice) {
	bool state = false;
	if (!pSerialPort->isOpen()) {
		pSerialPort->setPortName(selectedDevice);
		pSerialPort->setBaudRate(QSerialPort::Baud115200);
		pSerialPort->setDataBits(QSerialPort::Data8);
		pSerialPort->setParity(QSerialPort::NoParity);
		pSerialPort->setStopBits(QSerialPort::OneStop);
		pSerialPort->setFlowControl(QSerialPort::NoFlowControl);
		state = pSerialPort->open(QIODevice::ReadWrite);
		if (!state) {
			pumpControllerView->errorMessage(pSerialPort->errorString().toStdString());
		}
	} else {
		pumpControllerView->errorMessage("Com port is open");
	}
	return state;
}
void Controller::cleaningAirSystem() {
	pumpControllerModel->clearBuffer();
	pumpControllerModel->cleaningAirSystem();
	sendCommand(2, 6);
}
void Controller::sendCommand(int length, int times) {
	auto& data = pumpControllerModel->sendCommandData;
	if (length <= 0 || !pSerialPort->isOpen()) {
		data.clear();
		return;
	}
	for (auto it = 0; it < times; ++it) {
		if (data.size() < static_cast<size_t>(length)) {
			break;
		}
		QByteArray sendBuffer;
		for (auto jt = 0; jt < length; ++jt) {
			sendBuffer.append(data.front());
			data.pop_front();
		}
		const int cartridge = sendBuffer[0] - 'A';
		const bool isCartridge = 0 <= cartridge && cartridge < NumValves;
		if (sendBuffer.size() > 1 && 'S' == sendBuffer[1]) {
			log->logEvent(sendBuffer[0]);
		}
		if (isCartridge && sendBuffer.size() > 1 && '6' == sendBuffer[1]) {
			pumpControllerView->changeCartridgeView(cartridge, true);
		}
		pSerialPort->write(sendBuffer);
		pSerialPort->waitForBytesWritten(150);
		std::this_thread::sleep_for(std::chrono::milliseconds(700));
		if (isCartridge) {
			pumpControllerView->changeCartridgeView(cartridge, false);
		}
	}
	data.clear();
}
void Controller::startUpAirDelivery(bool shuffle) {
	if (!isReady()) {
		return;
	}
	clearBuffer();
	auto& queue = pumpControllerModel->deliveryQueue;
	if (queue.empty()) {
		if (shuffle) {
			pumpControllerModel->randomGasAirDelivery();
		} else {
			pumpControllerModel->sequenceGasAirDelivery();
		}
	}
	for (auto it = 0; it < S_COMMAND_LENGTH && !queue.empty(); ++it) {
		pumpControllerModel->sendCommandData.push_back(queue.front());
		queue.pop_front();
	}
	sendCommand(S_COMMAND_LENGTH, 1);
}
void Controller::prepareTheGasAirMixture() {
	clearBuffer();
	pumpControllerModel->calculatePrepareTheGasAirMixture();
	sendCommand(SIXTH_COMMAND_LENGTH, NumValves);
	settings->saveWorkspace();
}
void Controller::changeGasSupplyTime(int time) {
	clearBuffer();
	pumpControllerModel->gasSupplyTime(time);
	sendCommand(3, NumValves);
}
void Controller::startUpShuffleAirDelivery() {
	startUpAirDelivery(true);
}
void Controller::startUpSequenceAirDelivery() {
	startUpAirDelivery(false);
}
void Controller::stopAirDelivery() {
	if (isReady()) {
		pumpControllerModel->clearBuffer();
		pumpControllerModel->stopAirSystem();
	sendCommand(S_COMMAND_LENGTH, 1);
	}
}
void Controller::valveCloseCommand(char valve = 'A') {
	if (isReady()) {
		clearBuffer();
		pumpControllerModel->valveCloseCommand(valve);
		sendCommand(S_COMMAND_LENGTH, 1);
	}
}
void Controller::manualSetting(const std::string& command) {
	clearBuffer();
	pumpControllerModel->addCustomCommand(command);
	sendCommand(static_cast<int>(command.length()), 1);
}
void Controller::clearBuffer() {
	pumpControllerModel->sendCommandData.clear();
}
void Controller::setStartValue(const double _value, const int _iter) {
		pumpControllerModel->setValue(_value, _iter);
}
void Controller::setStartValue(const int _value, const int _iter) {
	pumpControllerModel->setValue(_value, _iter);
}
bool Controller::isReady() const {
	return readyToGo;
}
void Controller::setReadyToGo(bool _readyToGo) {
	readyToGo = _readyToGo;
}
int Controller::getSupplyTime() const {
	return pumpControllerModel->getSupplyTime();
}
bool Controller::setSupplyTime(int temp) {
	return pumpControllerModel->setSupplyTime(temp);
}
int Controller::getDelayTime() const {
	return pumpControllerModel->getDelayTime();
}
bool Controller::setDelayTime(int temp) {
	return pumpControllerModel->setDelayTime(temp);
}
void Controller::saveCurrentWorkSpace() {
	settings->saveWorkspace();
}
void Controller::setComPortName(const std::string& name) {
	pumpControllerModel->setComPortName(name);
}
std::string Controller::getComPortName() const {
	return pumpControllerModel->getComPortName();
}
void Controller::setWorkingVolume(int vol) {
	pumpControllerModel->setWorkingVolume(vol);
}
void Controller::setTimesMode(bool mode) {
	pumpControllerModel->setTimesMode(mode);
}
void Controller::resetDelivery() {
	pumpControllerModel->deliveryQueue.clear();
}
int Controller::getWorkingVolume() const {
	return pumpControllerModel->getWorkingVolume();
}
bool Controller::isBufferClear() {
	return pumpControllerModel->isBufferClear();
}