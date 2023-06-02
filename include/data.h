#pragma once
#include <M5Stack.h>
#include <TinyGPS++.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <time.h>

struct DateTime {
	int year;
	int month;
	int day;
	int hour;
	int minute;
	int second;

	DateTime();
	DateTime(TinyGPSDate&, TinyGPSTime&);
	DateTime(int year, int month, int day, int hour, int minute, int second);

	std::string toString();
	uint unixTime();
};

struct Vector3 {
	float x;
	float y;
	float z;

	Vector3();
	Vector3& operator+=(const Vector3&);
	Vector3& operator-=(const Vector3&); // die folgenden methoden und operatoren
	Vector3 operator+(const Vector3&) const;
	Vector3 operator-(const Vector3&) const;
	Vector3 operator/(float) const;
	Vector3 operator/=(float) const;
	float distance(const Vector3& other) const;
	float amount() const;
	std::string toString();
};

struct GpsData {
	double longitude;
	double latitude;
	double altitude; // in meters above 0
	double velocity; // in m/s

	GpsData();
	std::string toString();
};

struct DataWrapper {
	std::string name;
	DateTime dateTime;
	Vector3 gyro;
	Vector3 accel;
	GpsData gps;

	DataWrapper();
	DataWrapper(std::string _name);
	DataWrapper(DateTime _datetime, Vector3 _gyro, Vector3 _accel, GpsData _gps);

	std::string toString();
	// void writeToSD();
	// static DataWrapper readDataForNewWrapper();
	void readDataFromSensors();
};

class Data {
	DataWrapper old;
	int giantSpikeCount;
	int largeSpikeCount;
	int smallSpikeCount;
	int verySmallSpikeCount;
	int consecutiveSpikeCount;
	int maxConsecutiveSpikeCount;
	int kopfsteinCounter;
	int counter;
	void getDescription();
	bool addNewWrapper(DataWrapper&);
	void calculateFromWrappers();

public:
	std::string strecke;
	uint zeit;
	double ort[2];
	int quality;
	std::string beschreibung;
	// constructors
	Data();
	Data(std::string strecke);
	// methods
	std::string toJson();
	// void write_data_on_sd();

	// set evrything back to 0
	void reset();

	// true if there is new Data
	bool defaultloop(DataWrapper&);
};
void readGPSRaw();

void initialise_sensors();