#include "userinterface.h"
#include <iostream>
#include <sstream>
#include <string>
#include "M5Stack.h"

int rects = 8;
int values[8] = {0, 0, 0, 0, 0, 0, 0, 0};
unsigned long timeStart = 0;
int delay_count = 0;
int schlagloch_count = 0;

void initialise_screen()
{
	m5.Lcd.init();
}

void set_time_start(unsigned long ms) { timeStart = ms; }
void add_to_time_start(unsigned long delay) { timeStart += delay; }

void set_delay_count(int i)
{
	delay_count = delay_count + i;
}
int get_delay_count() { return delay_count; }

void add_schlagloch()
{
	schlagloch_count++;
}
int change_values(int x)
{
	return x * 1.4;
}

void get_new_value(int x)
{
	// values anpassen an die höhe der balken
	// x = filler * 1,4
	x = change_values(x);
	for (int i = 7; i > 0; i--)
	{
		values[i] = values[i - 1];
	}
	values[0] = x;
}

void reset_values(){
	for (int i = 0; i < rects; i++) values[i] = 0;
}

void draw_graph()
{
	// Screen Size 320 x 240
	for (int i = 0; i < rects; i++)
	{
		m5.Lcd.fillRect(i * 40, 62 + (140 - values[i]), 40, values[i], TFT_WHITE);
		m5.Lcd.drawRect(i * 40, 62 + (140 - values[i]), 40, values[i], TFT_BLACK);
	}
}

void home_screen_fixed()
{

	m5.Lcd.fillScreen(TFT_BLACK);

	// Title
	m5.Lcd.setTextSize(2);
	m5.Lcd.setTextDatum(TC_DATUM);
	m5.Lcd.drawString("Fahrt zur Aufzeichnung der", 160, 0);
	m5.Lcd.drawString("Bodenbeschaffenheit", 160, 30);
	m5.Lcd.drawString("starten?", 160, 60);
	m5.Lcd.setTextDatum(TL_DATUM);
	// Connection
	m5.Lcd.drawString("Connection Status:", 35, 125);
	// Bottom text
	m5.Lcd.setTextSize(3);
	m5.Lcd.drawString("PRESS TO START", 35, 190);
	m5.Lcd.fillTriangle(140, 218, 180, 218, 160, 238, TFT_WHITE);
}
void home_screen_update(bool connection)
{
	m5.Lcd.fillRect(260, 110, 40, 40, TFT_BLACK);
	if (connection)
	{
		m5.Lcd.drawCircle(280, 132, 20, TFT_GREEN);
		m5.Lcd.drawLine(290, 120, 280, 145, TFT_GREEN);
		m5.Lcd.drawLine(280, 145, 270, 135, TFT_GREEN);
	}
	else
	{
		m5.Lcd.drawCircle(280, 132, 20, TFT_RED);
		m5.Lcd.drawLine(290, 115, 270, 150, TFT_RED);
		m5.Lcd.drawLine(270, 115, 290, 150, TFT_RED);
	}
}

void run_screen_fixed()
{
	// top part of the screen
	m5.Lcd.fillScreen(TFT_BLACK);
	m5.Lcd.drawLine(0, 60, 320, 60, TFT_WHITE);
	m5.Lcd.drawLine(80, 60, 80, 0, TFT_WHITE);
	m5.Lcd.drawLine(160, 60, 160, 0, TFT_WHITE);
	m5.Lcd.drawLine(240, 60, 240, 0, TFT_WHITE);

	// Zeit rect
	m5.Lcd.setTextSize(2);
	m5.Lcd.setTextDatum(TC_DATUM);
	m5.Lcd.drawString("Zeit", 40, 0);
	m5.Lcd.setTextDatum(TL_DATUM);

	// quality rect
	//m5.Lcd.drawString("O", 85, 0);
	//m5.Lcd.drawLine(82, 12, 97, 1, TFT_WHITE);
	//m5.Lcd.setTextSize(1);
	//m5.Lcd.drawString("Qualitaet", 100, 2);

	// strecke rect
	m5.Lcd.setTextSize(1);
	m5.Lcd.setTextDatum(TC_DATUM);
	m5.Lcd.drawString("Strecke", 200, 0);
	m5.Lcd.setTextDatum(TL_DATUM);

	// connection rect
	m5.Lcd.setTextSize(1);
	m5.Lcd.drawString("Verbindung", 250, 0);

	// lower part of the screen
	m5.Lcd.setTextSize(3);
	m5.Lcd.drawLine(0, 203, 320, 203, TFT_WHITE);
	m5.Lcd.drawLine(105, 203, 105, 240, TFT_WHITE);
	m5.Lcd.drawLine(210, 203, 210, 240, TFT_WHITE);
	m5.Lcd.drawCentreString("Pause", 50, 210, 1);
	m5.Lcd.drawCentreString("Stop", 160, 210, 1);
	m5.Lcd.setTextSize(2);
	m5.Lcd.setTextDatum(TC_DATUM);
	m5.Lcd.drawString("Resume", 265, 215);
}

void run_screen_updating(bool connection, bool is_paused, int strecke) {

	// fill time
	m5.Lcd.fillRect(0, 20, 79, 39, TFT_BLACK);
	// fill graph
	m5.Lcd.fillRect(0, 61, 320, 139, TFT_BLACK);
	// fill connection
	m5.Lcd.fillRect(260, 12, 40, 40, TFT_BLACK);
	// fill is_paused
	//m5.Lcd.fillRect(81, 20, 79, 39, TFT_BLACK);
	m5.Lcd.fillRect(81,0,79,59,TFT_BLACK);
	// fill Strecke
	m5.Lcd.fillRect(161, 20, 79, 39, TFT_BLACK);
	draw_graph();

	// Quality 
	//m5.Lcd.setTextDatum(TC_DATUM);
	//m5.Lcd.drawNumber(quality,120,30);
	//m5.Lcd.setTextDatum(TL_DATUM);
	//is_paused:
	if(is_paused)
	{
	m5.Lcd.setTextDatum(TC_DATUM);
	m5.Lcd.drawString("paused", 120,0);
	m5.Lcd.setTextDatum(TL_DATUM);
	m5.Lcd.fillTriangle(90,50,150,50,120,20,TFT_YELLOW);
	m5.Lcd.fillRect(118,25,5,15,TFT_BLACK);
	m5.Lcd.fillCircle(120,45,3,TFT_BLACK);
	}
	else
	{
	m5.Lcd.setTextSize(1);
	m5.Lcd.setTextDatum(TC_DATUM);
	m5.Lcd.drawString("running", 120,0);
	m5.Lcd.setTextDatum(TL_DATUM);	
	m5.Lcd.drawCircle(120, 32, 20, TFT_GREEN);
	m5.Lcd.drawLine(130, 20, 120, 45, TFT_GREEN);
	m5.Lcd.drawLine(120, 45, 110, 35, TFT_GREEN);

	}
	m5.Lcd.setTextSize(2);
	// Distanz zurückgelegt
	std::string myString1 = "";
	std::stringstream distance_output(myString1);
	distance_output << strecke << "m";
	m5.Lcd.setTextDatum(TC_DATUM);
	m5.Lcd.drawString(distance_output.str().c_str(), 200, 30);
	m5.Lcd.setTextDatum(TL_DATUM);

	// connection symbol , TODO: variable austauschen (platzhalter)
	if (connection)
	{
		m5.Lcd.drawCircle(280, 32, 20, TFT_GREEN);
		m5.Lcd.drawLine(290, 20, 280, 45, TFT_GREEN);
		m5.Lcd.drawLine(280, 45, 270, 35, TFT_GREEN);
	}
	else
	{
		m5.Lcd.drawCircle(280, 32, 20, TFT_RED);
		m5.Lcd.drawLine(290, 15, 270, 50, TFT_RED);
		m5.Lcd.drawLine(270, 15, 290, 50, TFT_RED);
	}

	// Zeit string Erstellung
	m5.Lcd.setTextSize(2);
	std::string myString = "";
	std::stringstream time_output(myString);
	long seconds = ((millis() - timeStart) / 1000);
	time_output << (seconds / 60) << ":" << (seconds % 60);
	m5.Lcd.setTextDatum(TC_DATUM);
	m5.Lcd.drawString(time_output.str().c_str(), 40, 30);
	m5.Lcd.setTextDatum(TL_DATUM);
}

void summary_screen(int strecke, int quality)
{
	m5.Lcd.fillScreen(TFT_BLACK);

	m5.Lcd.setTextSize(2);

	// grid
	m5.Lcd.drawLine(160, 0, 160, 200, TFT_WHITE);
	m5.Lcd.drawLine(0, 100, 320, 100, TFT_WHITE);

	m5.Lcd.setTextDatum(TC_DATUM);

	// upper left corner (time passed)
	std::string myString1 = "";
	std::stringstream time_output(myString1);
	long seconds = ((millis() - timeStart) / 1000);
	time_output << (seconds / 60) << ":" << (seconds % 60);
	m5.Lcd.drawString("Zeit gefahren", 80, 20);
	m5.Lcd.drawString(time_output.str().c_str(), 80, 60);

	// upper right corner ( ... )
	std::string myString2 = "";
	std::stringstream strecke_output(myString2);
	strecke_output << strecke << "m";
	m5.Lcd.drawString("Strecke", 242, 10);
	m5.Lcd.drawString("zurueckgelegt", 242, 30);
	m5.Lcd.drawString(strecke_output.str().c_str(), 240, 60);

	// lower left corner ( ... )
	m5.Lcd.drawString("Durchfahrene", 80, 110);
	m5.Lcd.drawString("Schlagloecher", 80, 130);
	m5.Lcd.drawNumber(schlagloch_count, 80, 160);

	// lower right corner ( ... )
	m5.Lcd.drawString("Durchschnitts", 242, 110);
	m5.Lcd.drawString("Qualitaet", 242, 130);
	m5.Lcd.drawNumber(quality, 240, 160);

	// bottom screen part
	m5.Lcd.setTextSize(3);
	m5.Lcd.drawLine(0, 200, 320, 200, TFT_WHITE);
	m5.Lcd.drawString("Back to start", 160, 210);
}