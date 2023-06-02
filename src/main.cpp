#include <Arduino.h>
#include <M5Stack.h>
#include <data.h>
#include <network.h>
#include <userinterface.h>

const std::string streckenName = "Gruppe_1_Westerberg";
DataWrapper wrapper;
Data data;
// Network network("WLAN_SSID", "WLAN_PASSWORT", "http://81.169.140.221:8080/OuM_Tracker-v1/MsgHandler?msg=");
Network network("WLAN_SSID", "WLAN_PASSWORT", "http://81.169.140.221:8080/OuM_Tracker-v1/MsgHandler?msg=");
// Network network("WLAN_SSID", "WLAN_PASSWORT", "http://81.169.140.221:8080/OuM_Tracker-v1/MsgHandler?msg=");
unsigned long LastCheck = 0;
unsigned long pauseStart = 0;
int state = 0;
float distanceAll = 0;
int isSecond = 0;
int qualityDurchschnitt = 0;
int amountDataUsed = 0;
bool is_paused;

void setup() {
	// put your setup code here, to run once:
	m5.begin();
	initialise_screen();
	initialise_sensors();
	Serial.begin(9600);
	data = Data(streckenName);
	wrapper = DataWrapper(streckenName);
	state = 0;
	distanceAll = 0;
	qualityDurchschnitt = 0;
	amountDataUsed = 0;
	home_screen_fixed();
	// data = Data("NameDerStrecke");
	state = 0;

	// TODO:Ausgabe auf dem M5
	home_screen_update(false);
	network.initialize_connection();
	// TODO Delete in actual program TEST only
	// m5.Lcd.setCursor(0, 0);
	// m5.Lcd.setTextSize(2);
	// m5.Lcd.fillScreen(TFT_BLACK);
	// m5.Lcd.println("Waiting\nfor first\nsignal");
}

// Delays for set amount of milliseconds while reading new gpsdata
void smartDelay(unsigned long ms) {
	unsigned long start = millis();
	do {
		readGPSRaw();
	} while (millis() - start <= ms);
}

void state_home_screen() {
	if (isSecond == 0) {
		home_screen_update(network.is_connected());
	}
	if (m5.BtnB.wasReleased()) {
		network.start_transmission(streckenName);
		state = 1;
		data.reset();
		set_time_start(millis());
		reset_values();
		isSecond = 0;
		distanceAll = 0;
		qualityDurchschnitt = 0;
		amountDataUsed = 0;
		run_screen_fixed();
		run_screen_updating(network.is_connected(), false, (int)distanceAll);
	}
}
void state_run_screen() {
	wrapper.readDataFromSensors();
	if (data.defaultloop(wrapper)) {
		get_new_value(data.quality);
		if (data.quality == 0)
			add_schlagloch();
		qualityDurchschnitt += (int)data.quality;
		amountDataUsed++;
		// data.write_data_on_sd(); // TODO remove this in final version
		network.send_json_to_webserver(data.toJson());
	}
	if (isSecond == 0) {
		run_screen_updating(network.is_connected(), false, (int)distanceAll);
		if (wrapper.gps.velocity > 0)
			distanceAll += wrapper.gps.velocity;
	}
	if (m5.BtnA.wasReleased()) {
		state = 2;
		run_screen_updating(network.is_connected(), true, (int)distanceAll); // TODO make it so true shows pause symbol
		is_paused = true;
		pauseStart = millis();
	}
	if (m5.BtnB.wasReleased()) {
		state = 3;
		network.end_transmission(streckenName);
		summary_screen((int)distanceAll, qualityDurchschnitt / amountDataUsed); // TODO: -1 Platzhalter für 1. zurückgelegte Meter und 2. Durchschnittsquality
	}
}

void state_run_screen_pause() {
	add_to_time_start(millis() - pauseStart);
	pauseStart = millis();
	if (m5.BtnB.wasReleased()) {
		state = 3;
		network.end_transmission(streckenName);
		summary_screen((int)distanceAll, qualityDurchschnitt / amountDataUsed); // TODO: -1 Platzhalter für 1. zurückgelegte Meter und 2. Durchschnittsquality
	}
	if (m5.BtnC.wasReleased()) {
		state = 1;
		is_paused = false;
		isSecond = 0;
		add_to_time_start(millis() - pauseStart);
	}
}

void state_summary_screen() {
	if (m5.BtnB.wasReleased()) {
		state = 0;
		home_screen_fixed();
	}
}

void loop() {
	// put your main code here, to run repeatedly:
	switch (state) {
	// ausganslage
	case 0:
		state_home_screen();
		break;
	// während der Fahrt
	case 1:
		state_run_screen();
		break;
	// Fahrtpausierung
	case 2:
		state_run_screen_pause();
		break;
	// End Übersicht
	case 3:
		state_summary_screen();
		break;
	}

	M5.update();
	smartDelay(10);
	isSecond++;

	if (isSecond == 100)
		isSecond = 0;
	set_delay_count(1);
}