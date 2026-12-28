#include "header.h"

/* Split a simple CSV row while retaining empty fields. */
int splitFields(char* buffer, char* fields[], int count)
{
    int n = 1;
    fields[0] = buffer;
    for (char* c = buffer; *c; ++c) {
        if (*c == '\n' || *c == '\r') { *c = 0; break; }
        if (*c == ',') {
            *c = 0;
            if (n == count) return 0;
            fields[n++] = c + 1;
        }
    }
    return n == count;
}

// I got help for these math functions but I edited them slightly
//adds up the calories from the array
double totalCalories(FitbitData fitbit[])
{
	double calories = 0;

	for (int i = 0; i < 1440; i++)
	{
		if (fitbit[i].calories == -1)
		{
			continue;
		}
		else
		{
			calories = calories + fitbit[i].calories;
		}
	}

	printf("total calories burned: %lf\n", calories);

	return calories;
}
//adds up all the distances from the array
double totalDistance(FitbitData fitbit[])
{
	double distance = 0;

	for (int i = 0; i < 1440; i++)
	{
		if (fitbit[i].distance == -1)
		{
			continue;
		}
		else
		{
			distance = distance + fitbit[i].distance;
		}
	}

	printf("total distance walked: %lf miles\n", distance);

	return distance;
}
//counts the total floors walked
int totalFloors(FitbitData fitbit[])
{
	int floors = 0;

	for (int i = 0; i < 1440; i++)
	{
		if (fitbit[i].floors == -1)
		{
			continue;
		}
		else
		{
			floors = floors + fitbit[i].floors;
		}
	}

	printf("total floors walked: %d\n", floors);

	return floors;
}
//counts the total steps
int totalSteps(FitbitData fitbit[])
{
	int steps = 0;

	for (int i = 0; i < 1440; i++)
	{
		if (fitbit[i].steps == -1)
		{
			continue;
		}
		else
		{
			steps = steps + fitbit[i].steps;
		}
	}

	printf("total steps taken: %d\n", steps);

	return steps;
}
//adds up all the heart rates and divides to find the average
double averageHeartRate(FitbitData fitbit[])
{
	double heartRate = 0;
	int count = 0;
	
	for (int i = 0; i < 1440; i++)
	{
		if (fitbit[i].heartRate != -1)
		{
			heartRate += fitbit[i].heartRate;
			++count;
		}
		else
		{
			continue;
		}

		
	}
	

	heartRate = count ? heartRate / count : 0;

	printf("average heart rate: %lf\n", heartRate);

	return heartRate;
}
//finds the max steps taken in a minute
int maxSteps(FitbitData fitbit[])
{
	int arraySize = 1440;
	int max = 0;
	

	for (int i = 0; i < arraySize; i++)
	{
		if (fitbit[i].steps > max)
		{
			max = fitbit[i].steps;
		
		}
	}

	printf("max steps taken: %d\n", max); 

	return max;
}