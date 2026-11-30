#include "settings.h"
#include "mainwindow.h"
#include "model.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

namespace {
QString key(const std::string& name) {
	return QString::fromStdString(name);
}
}

Settings::Settings(std::shared_ptr<PumpControllerModel> pModel, MainWindow* pView)
		 : pumpControllerModel{std::move( pModel )}, pumpControllerView { pView } {}

void Settings::saveWorkspace() {
	QFile settingFile(key(settingsFileName));
	if (!settingFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		return;
	}

	const auto windowPosition = pumpControllerView->getWindowPos();
	QJsonArray geometry{ windowPosition.first, windowPosition.second };

	QJsonArray concentration;
	for (auto it = 0; it < NumValves; it++) {
		concentration.append(pumpControllerModel->getValue(it));
	}

	QJsonObject settings;
	settings[key(cstrWorkingVolume)] = pumpControllerModel->getWorkingVolume();
	settings[key(cstrSupplyTimes)] = pumpControllerModel->getSupplyTime();
	settings[key(cstrDelayTimes)] = pumpControllerModel->getDelayTime();
	settings[key(cstrComPort)] = key(pumpControllerModel->getComPortName());
	settings[key(cstrConcentration)] = concentration;
	settings[key(cstrGeometry)] = geometry;

	settingFile.write(QJsonDocument(settings).toJson(QJsonDocument::Indented));
}
void Settings::loadWorkspace() {
	QFile settingFile(key(settingsFileName));
	if (!settingFile.open(QIODevice::ReadOnly)) {
		return;
	}

	QJsonParseError error{};
	const auto document = QJsonDocument::fromJson(settingFile.readAll(), &error);
	if (error.error != QJsonParseError::NoError || !document.isObject()) {
		return;
	}
	const auto object = document.object();

	if (const auto value = object.value(key(cstrComPort)); value.isString()) {
		pumpControllerModel->setComPortName(value.toString().toStdString());
	}
	if (const auto value = object.value(key(cstrSupplyTimes)); value.isDouble()) {
		pumpControllerModel->setSupplyTime(value.toInt());
	}
	if (const auto value = object.value(key(cstrDelayTimes)); value.isDouble()) {
		pumpControllerModel->setDelayTime(value.toInt());
	}
	if (const auto value = object.value(key(cstrWorkingVolume)); value.isDouble()) {
		pumpControllerModel->setWorkingVolume(value.toInt());
	}

	const auto concentration = object.value(key(cstrConcentration)).toArray();
	for (auto i = 0; i < NumValves && i < concentration.size(); ++i) {
		pumpControllerModel->setValue(concentration.at(i).toDouble(), i);
	}

	const auto geometry = object.value(key(cstrGeometry)).toArray();
	if (geometry.size() >= 2) {
		for (auto it = 0; it < 2; ++it) {
			windowPos[it] = geometry.at(it).toInt();
		}
		pumpControllerView->setWindowPos(windowPos);
	}
}
