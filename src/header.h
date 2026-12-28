#ifndef HEADER_H
#define HEADER_H

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef enum sleep
{
	NONE = 0, ASLEEP = 1, AWAKE = 2, REALLYAWAKE = 3
} Sleep;

typedef struct fitbit
{
	char patient[10];
	char minute[9];
	double calories;
	double distance;
	int floors;
	int heartRate;
	int steps;
	enum sleep sleepLevel;
} FitbitData;


int splitFields(char* buffer, char* fields[], int count);

//total calories
double totalCalories(FitbitData fitbit[]);

//total distance
double totalDistance(FitbitData fitbit[]);

//total floors
int totalFloors(FitbitData fitbit[]);

//total steps
int totalSteps(FitbitData fitbit[]);

//average heart rate
double averageHeartRate(FitbitData fitbit[]);

//max steps
int maxSteps(FitbitData fitbit[]);

#endif 
