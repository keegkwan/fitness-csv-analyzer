#include "header.h"

int main(void)
{
	//variables
	FitbitData fitbit[1440] = {0};
	char buffer[100] = {0};
	int i = 0;
	char* fields[8];
	for (int j = 0; j < 1440; ++j) fitbit[j].heartRate = -1;

	//open input and output files
	FILE* inputStream = fopen("FitbitData.csv", "r");
	FILE* outputStream = fopen("results.csv", "w");
	if (inputStream)
	{
		//checking
		printf("file opened successfully.\n");
	}
	else
	{
		fprintf(stderr, "file didnt open\n");
        if (outputStream) fclose(outputStream);
        return 1;
	}

	//more variables because im unorganized
	if (!outputStream) { fclose(inputStream); return 1; }
    char targetarr[100] = { 0 };
	if (!fgets(targetarr, sizeof targetarr, inputStream)) { fclose(inputStream); fclose(outputStream); return 1; }
	strtok(targetarr, ",");
	char* target = strtok(NULL, ",");
    if (!target || strlen(target) >= sizeof fitbit[0].patient) { fclose(inputStream); fclose(outputStream); return 1; }
	//getting the target id

	//puts(target);
	//printf("\n");
	fgets(buffer, sizeof(buffer), inputStream);
	

	printf("\n\n tracked target:  %s\n\n", target);
	fprintf(outputStream, "Patient, minute, calories, distance, floors, heart, steps, sleep_level\n");

	//loop until the end of the file
	while (i < 1440 && fgets(buffer, sizeof(buffer), inputStream) != NULL)
	{//file opened successfully

		//finding the first comma and last comma functions for filling in the data
		if (!splitFields(buffer, fields, 8) || !*fields[1] || strlen(fields[1]) >= sizeof fitbit[0].minute) continue;
        char* patientString = fields[0];
		

		//if the ids are the same itll read them
		if (strcmp(patientString, target) == 0)
		{
			strcpy(fitbit[i].patient, patientString);
			strcpy(fitbit[i].minute, fields[1]);
			int duplicate = 0;
			//checking for duplicates using a variable
			for (int j = 0; j < i; j++)
			{
				if (strcmp(fitbit[i].minute, fitbit[j].minute) == 0 && strcmp(fitbit[i].patient, fitbit[j].patient) == 0)
				{
					duplicate = 1;
				}
			}
			if (duplicate == 1)
			{
				continue;
			}
			//use string tok to add the data to the array
			fitbit[i].calories = atof(*fields[2] ? fields[2] : "-1");
			fitbit[i].distance = atof(*fields[3] ? fields[3] : "-1");
			fitbit[i].floors = atoi(*fields[4] ? fields[4] : "-1");
			fitbit[i].heartRate = atoi(*fields[5] ? fields[5] : "-1");
			fitbit[i].steps = atoi(*fields[6] ? fields[6] : "-1");
			fitbit[i].sleepLevel = atoi(*fields[7] ? fields[7] : "0");



			
			//printf("%s\n", buffer);
			//print to the console
			printf("patient id: %s\n", fitbit[i].patient);
			printf("minute: %s\n", fitbit[i].minute);
			printf("Calories: %lf\n", fitbit[i].calories);
			printf("distance: %lf\n", fitbit[i].distance);
			printf("floors: %d\n", fitbit[i].floors);
			printf("Heart Rate: %d\n", fitbit[i].heartRate);
			printf("Steps: %d\n", fitbit[i].steps);
			printf("Sleep Level: %d\n\n", fitbit[i].sleepLevel);

			//ignore this it didnt happen
			/*fprintf(outputStream, "%s,", fitbit[i].patient);
			fprintf(outputStream, "%s,", fitbit[i].minute);
			fprintf(outputStream, "%lf,", fitbit[i].calories);
			fprintf(outputStream, "%lf,", fitbit[i].distance);
			fprintf(outputStream, "%d,", fitbit[i].floors);
			fprintf(outputStream, "%d,", fitbit[i].heartRate);
			fprintf(outputStream, "%d,", fitbit[i].steps);
			fprintf(outputStream, "%d\n", fitbit[i].sleepLevel);*/

			i++;
		}
	}
	
	//print out to the results file
	//puts(target);
	fprintf(outputStream, "\n total calories burned %lf", totalCalories(fitbit));
	fprintf(outputStream, "\n total distance %lf", totalDistance(fitbit));
	fprintf(outputStream, "\n total floors %d", totalFloors(fitbit));
	fprintf(outputStream, "\n total steps  %d", totalSteps(fitbit));
	fprintf(outputStream, "\n average heart rate %lf", averageHeartRate(fitbit));
	fprintf(outputStream, "\n max steps %d \n\n", maxSteps(fitbit));



	//prints to the results file all the data
	for (int j = 0; j < i; j++)
	{

		fprintf(outputStream, "%s,", fitbit[j].patient);
		fprintf(outputStream, "%s,", fitbit[j].minute);
		fprintf(outputStream, "%lf,", fitbit[j].calories);
		fprintf(outputStream, "%lf,", fitbit[j].distance);
		fprintf(outputStream, "%d,", fitbit[j].floors);
		fprintf(outputStream, "%d,", fitbit[j].heartRate);
		fprintf(outputStream, "%d,", fitbit[j].steps);
		fprintf(outputStream, "%d\n", fitbit[j].sleepLevel);
	}




	//close my files

	fclose(outputStream);
	fclose(inputStream);
	return 0;



}