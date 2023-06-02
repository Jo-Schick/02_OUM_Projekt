#pragma once
#include <M5Stack.h>
#include <iostream>
#include <sstream>
#include <string>

void initialise_screen();
void add_schlagloch();
void set_delay_count(int);
int get_delay_count();
void state_machine();
int change_values(int);
void get_new_value(int);
void draw_graph();
void home_screen_fixed();
void home_screen_update(bool);
void run_screen_fixed();
void run_screen_updating(bool, bool, int);
void set_time_start(unsigned long);
unsigned long getTimeStart();
void summary_screen(int, int);
void add_to_time_start(unsigned long);
unsigned long get_time_start();
void reset_values();