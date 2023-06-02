#include "data.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "M5Stack.h"
#include "TinyGPS++.h"

HardwareSerial GPSRaw(2);
TinyGPSPlus tinyGps;

void initialise_sensors() {
	m5.Imu.imuType = m5.Imu.IMU_MPU6886;
	m5.Mpu6886.Init();
	GPSRaw.begin(9600, SERIAL_8N1, 16,
				 17); // vielleicht die pins tauchen falls es ekine daten gibt
	// SD.begin();
	tinyGps = TinyGPSPlus();
}

void readGPSRaw() {
	if (GPSRaw.available()) {
		tinyGps.encode(GPSRaw.read());
		// Serial.println("ENCODING");
	}
}

void Data::reset() {
	this->counter = 0;
	this->old = DataWrapper(this->strecke);
	this->giantSpikeCount = 0;
	this->largeSpikeCount = 0;
	this->maxConsecutiveSpikeCount = 0;
	this->consecutiveSpikeCount = 0;
	this->smallSpikeCount = 0;
	this->verySmallSpikeCount = 0;
	this->kopfsteinCounter = 0;
}

bool Data::addNewWrapper(DataWrapper& newWrapper) {
	float difGZ = abs(this->old.gyro.z - newWrapper.gyro.z);
	float difGY = abs(this->old.gyro.y - newWrapper.gyro.y);
	float difGX = abs(this->old.gyro.x - newWrapper.gyro.x);
	float difAZ = abs(this->old.accel.z - newWrapper.accel.z);
	// Serial.println("ADDWRAPPER:");
	// Serial.println(newWrapper.toString().c_str());
	//  check for jumps
	if (difGZ > 200 || difAZ > 12) {
		this->quality = 0;
		this->zeit = newWrapper.dateTime.unixTime();
		this->ort[0] = newWrapper.gps.latitude;
		this->ort[1] = newWrapper.gps.longitude;
		this->beschreibung = "Schlagloch";
		this->reset();
		return true;
	} else if (difAZ > 6) {
		this->quality = 10;
		this->zeit = newWrapper.dateTime.unixTime();
		this->ort[0] = newWrapper.gps.latitude;
		this->ort[1] = newWrapper.gps.longitude;
		this->beschreibung = "Bordsteinkante";
		this->reset();
		return true;
	} else if (difAZ > 3) {
		if (this->kopfsteinCounter >= 4) {
			this->quality = 20;
			this->zeit = newWrapper.dateTime.unixTime();
			this->ort[0] = newWrapper.gps.latitude;
			this->ort[1] = newWrapper.gps.longitude;
			this->beschreibung = "Kopfstein";
			this->reset();
			return true;
		} else {
			this->kopfsteinCounter++;
		}
	} else if (difGZ > 150) {
		this->giantSpikeCount++;
		this->consecutiveSpikeCount++;
	} else if (difGZ > 125 || difGY > 75 || difGX > 75) {
		this->largeSpikeCount++;
		this->consecutiveSpikeCount++;
	} else if (difGZ > 75 || (difGY > 45 || difGX > 45)) {
		this->smallSpikeCount++;
		this->consecutiveSpikeCount++;
	} else if (difGZ > 30 || (difGY > 25 || difGX > 25)) {
		this->verySmallSpikeCount++;
		this->consecutiveSpikeCount++;
	} else {
		if (this->consecutiveSpikeCount > this->maxConsecutiveSpikeCount)
			this->maxConsecutiveSpikeCount = this->consecutiveSpikeCount;
		this->consecutiveSpikeCount = 0;
	}
	this->old = newWrapper;
	return false;
}

void Data::calculateFromWrappers() {
	this->zeit = this->old.dateTime.unixTime();
	this->ort[0] = this->old.gps.longitude;
	this->ort[1] = this->old.gps.latitude;

	this->quality = 100;
	this->quality -= (giantSpikeCount * 15);
	this->quality -= (largeSpikeCount * 10);
	this->quality -= (smallSpikeCount * 5);
	this->quality -= (verySmallSpikeCount);
	this->quality -= maxConsecutiveSpikeCount;
	if (quality > 100)
		quality = 100;
	this->getDescription();
}

bool Data::defaultloop(DataWrapper& newWrapper) {
	newWrapper.readDataFromSensors();
	// Serial.print("Wrapper!");
	// Serial.println(newWrapper.dateTime.toString().c_str());
	// Serial.println(newWrapper.accel.toString().c_str());
	Serial.println(newWrapper.toString().c_str());
	if (newWrapper.gps.velocity == -1 || newWrapper.dateTime.day < 0 || newWrapper.dateTime.month < 0 || newWrapper.gps.latitude == -1 || newWrapper.dateTime.hour < 0) {
		Serial.println("Abbruch!");
		return false; // TODO falsche werte nicht aussortieren
	}
	this->counter++;
	if (this->addNewWrapper(newWrapper)) {
		this->reset();
		return true;
	}
	if (this->counter == 200) {
		this->calculateFromWrappers();
		this->reset();
	}
	// Serial.println("NACH IF:");
	// Serial.println(newWrapper.toString().c_str());
	return !this->counter;
}

void Data::getDescription() {
	if (this->quality < 0) {
		this->quality = 15;
		this->beschreibung = "Kopfstein";
	} else if (this->quality <= 30) {
		// Pflaster
		this->beschreibung = "Pflaster";
	} else if (this->quality <= 40) {
		// Kies/Schotter
		this->beschreibung = "Schotter";
	} else if (this->quality <= 60) {
		// Feldweg
		this->beschreibung = "Feldweg";
	} else {
		// Asphalt
		this->beschreibung = "Asphalt";
	}
}

#pragma region Vector3

Vector3& Vector3::operator+=(const Vector3& other) {
	this->x += other.x;
	this->y += other.y;
	this->z += other.z;
	return *this;
}

Vector3& Vector3::operator-=(const Vector3& other) {
	this->x -= other.x;
	this->y -= other.y;
	this->z -= other.z;
	return *this;
}

float Vector3::distance(const Vector3& other) const {
	float dx = other.x - this->x;
	float dy = other.y - this->y;
	float dz = other.z - this->z;
	return sqrt(dx * dx + dy * dy + dz * dz);
}

std::string Vector3::toString() {
	std::string str = "";
	std::stringstream s_str(str);
	s_str << "(" << this->x << ", " << this->y << ", " << this->z << ")";
	return s_str.str();
}

#pragma endregion

#pragma region DataLocal

// void Data::write_data_on_sd() {
// 	std::string path = "/";
// 	path.append(this->strecke);
// 	path.append(".txt");
// 	auto file = SD.open(path.c_str(), FILE_APPEND);
// 	file.print(this->toJson().c_str());
// 	file.close();
// }

std::string Data::toJson() {
	// printf("[APP] Creating json now\n");
	std::string json = "";
	std::stringstream sJson(json);
	// manual conversion to json must not be like this in the end
	sJson << "{" << '"' << "Strecke" << '"' << " : " << '"' << this->strecke << '"' << ","
		  << '"' << "Zeit" << '"' << " : " << this->zeit << ","
		  << '"' << "Ort" << '"' << " : "
		  << "[" << this->ort[0] << "," << this->ort[1] << "]"
		  << ","
		  << '"' << "Qualitaet" << '"' << " : " << this->quality << ","
		  << '"' << "Beschreibung" << '"' << " : " << '"' << this->beschreibung << '"' << "}";
	return sJson.str();
}

Data::Data() {
	this->beschreibung = "Not Set";
	this->ort[0] = -1;
	this->ort[1] = -1;
	this->quality = -1;
	this->strecke = "No Name Given";
	this->zeit = 0;
	this->reset();
}

Data::Data(std::string strecke) {
	this->beschreibung = "Not Set";
	this->ort[0] = -1;
	this->ort[1] = -1;
	this->quality = -1;
	this->strecke = strecke;
	this->zeit = 0;
}

Vector3::Vector3() {
	this->x = -1;
	this->y = -1;
	this->z = -1;
}

#pragma endregion

#pragma region GpsData
GpsData::GpsData() {
	this->altitude = -1;
	this->latitude = -1;
	this->longitude = -1;
	this->velocity = 0;
}

std::string GpsData::toString() {
	std::string temp = "";
	std ::stringstream stemp(temp);

	stemp << "Latitude: " << this->latitude << "\nLongitude: " << this->longitude
		  << "\nAltitude: " << this->altitude << "m\nVelocity: " << this->velocity
		  << " m/s";
	return stemp.str();
}

#pragma endregion

#pragma region DateTime

DateTime::DateTime() : DateTime(-1, -1, -1, -1, -1, -1) {
}
DateTime::DateTime(TinyGPSDate& date, TinyGPSTime& time) : DateTime(date.year(), (date.month()), date.day(), time.hour(), time.minute(), time.second()) {}

DateTime::DateTime(int year, int month, int day, int hour, int minute,
				   int second) {
	this->year = year;
	this->month = month;
	this->day = day;
	this->hour = hour;
	this->minute = minute;
	this->second = second;
}

std::string DateTime::toString() {
	std::string returnString;
	std::stringstream stringStream(returnString);
	stringStream << "Date: " << this->day << '.' << this->month << '.'
				 << this->year << "\n"
				 << "Time: " << this->hour << ':' << this->minute << ':'
				 << this->second;
	return stringStream.str();
}

uint DateTime::unixTime() {
	uint unix = 0;
	unix += (this->year - 1970) * 31536000;
	unix += this->month * 2629746;
	unix += this->day * 86400;
	unix += this->hour * 3600;
	unix += this->minute * 60;
	unix += this->second;
	return unix;
}
#pragma endregion

#pragma region DataWrapper

DataWrapper::DataWrapper() : DataWrapper("NotNamed") {
}

DataWrapper::DataWrapper(std::string _name) { this->name = _name; }

DataWrapper::DataWrapper(DateTime _datetime, Vector3 _gyro, Vector3 _accel,
						 GpsData _gps)
	: dateTime(_datetime), gyro(_gyro), accel(_accel), gps(_gps) {
	this->name = "NotNamed";
}

std::string DataWrapper::toString() {
	std::string returnString;
	std::stringstream stringStream(returnString);
	stringStream << this->dateTime.toString() << "\n";
	stringStream << "Acceleration: " << this->accel.toString() << "\n";
	stringStream << "Rotation: " << this->gyro.toString() << "\n";
	stringStream << this->gps.toString() << "\n";

	return stringStream.str();
}

// void DataWrapper::writeToSD() {

// 	std::string path = "/";
// 	path.append(this->name);
// 	path.append(".txt");
// 	auto file = SD.open(path.c_str(), FILE_APPEND);
// 	file.print(this->toString().c_str());
// 	file.close();
// }

void DataWrapper::readDataFromSensors() {
	// setup structs to save data in

	// read data from accelerometer and gyroskop
	m5.IMU.getGyroData(&gyro.x, &gyro.y, &gyro.z);
	m5.IMU.getAccelData(&accel.x, &accel.y, &accel.z);

	if (tinyGps.location.isValid()) {
		this->gps.altitude = tinyGps.altitude.meters();
		this->gps.latitude = tinyGps.location.lat();
		this->gps.longitude = tinyGps.location.lng();
		this->gps.velocity = tinyGps.speed.mps();
	}
	if (tinyGps.date.isValid()) {
		this->dateTime.day = tinyGps.date.day();
		this->dateTime.month = tinyGps.date.month();
		this->dateTime.year = tinyGps.date.year();
	}
	if (tinyGps.time.isValid()) {
		this->dateTime.hour = tinyGps.time.hour();
		this->dateTime.minute = tinyGps.time.minute();
		this->dateTime.second = tinyGps.time.second();
	}
}
#pragma endregion