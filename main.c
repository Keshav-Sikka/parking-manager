#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 20

struct Vehicle {
    char number[20];
    char type[10];
    time_t entryTime;
};

struct Vehicle parking[MAX];
int occupied[MAX] = {0};
int totalMoney = 0;

void saveParkingData() {
    FILE *fp = fopen("parking_data.txt", "w");

    for (int i = 0; i < MAX; i++) {
        if (occupied[i]) {
            fprintf(fp, "%s %s %ld\n",
                    parking[i].number,
                    parking[i].type,
                    parking[i].entryTime);
        }
    }

    fclose(fp);
}

void loadParkingData() {
    FILE *fp = fopen("parking_data.txt", "r");

    if (fp == NULL)
        return;

    char num[20], type[10];
    long entry;
    int slot = 0;

    while (fscanf(fp, "%s %s %ld", num, type, &entry) == 3 && slot < MAX) {
        strcpy(parking[slot].number, num);
        strcpy(parking[slot].type, type);
        parking[slot].entryTime = (time_t)entry;
        occupied[slot] = 1;
        slot++;
    }

    fclose(fp);
}

void logEvent(char message[]) {
    FILE *fp = fopen("session_log.txt", "a");

    time_t now = time(NULL);

    fprintf(fp, "%s : %s", message, ctime(&now));

    fclose(fp);
}

void addHistory(char num[], char type[], int fee) {
    FILE *fp = fopen("history.txt", "a");

    time_t now = time(NULL);

    fprintf(fp, "%s %s Fee=%d Exit=%s",
            num,
            type,
            fee,
            ctime(&now));

    fclose(fp);
}

void parkVehicle() {

    char num[20], type[10];

    printf("Enter vehicle number: ");
    scanf("%s", num);

    for (int i = 0; i < MAX; i++) {
        if (occupied[i] && strcmp(parking[i].number, num) == 0) {
            printf("Vehicle already parked.\n");
            return;
        }
    }

    printf("Enter type (Car/Bike): ");
    scanf("%s", type);

    for (int i = 0; i < MAX; i++) {

        if (!occupied[i]) {

            strcpy(parking[i].number, num);
            strcpy(parking[i].type, type);
            parking[i].entryTime = time(NULL);

            occupied[i] = 1;

            saveParkingData();

            char msg[100];
            sprintf(msg, "Vehicle %s parked", num);
            logEvent(msg);

            printf("Vehicle parked at slot %d\n", i);

            return;
        }
    }

    printf("Parking Full.\n");
}

void removeVehicle() {

    char num[20];

    printf("Enter vehicle number: ");
    scanf("%s", num);

    for (int i = 0; i < MAX; i++) {

        if (occupied[i] && strcmp(parking[i].number, num) == 0) {

            time_t exitTime = time(NULL);

            double hours = difftime(exitTime, parking[i].entryTime) / 3600.0;

            if (hours < 1)
                hours = 1;

            int fee;

            if (strcmp(parking[i].type, "Car") == 0 ||
                strcmp(parking[i].type, "car") == 0)
                fee = (int)(hours * 50);
            else
                fee = (int)(hours * 30);

            totalMoney += fee;

            addHistory(parking[i].number, parking[i].type, fee);

            char msg[100];
            sprintf(msg, "Vehicle %s removed", num);
            logEvent(msg);

            occupied[i] = 0;

            saveParkingData();

            printf("Vehicle removed.\n");
            printf("Parking fee = %d\n", fee);

            return;
        }
    }

    printf("Vehicle not found.\n");
}

void showVehicles() {

    int empty = 1;

    for (int i = 0; i < MAX; i++) {

        if (occupied[i]) {

            printf("\nSlot %d\n", i);
            printf("Number : %s\n", parking[i].number);
            printf("Type   : %s\n", parking[i].type);

            empty = 0;
        }
    }

    if (empty)
        printf("No vehicles parked.\n");
}

void searchVehicle() {

    char num[20];

    printf("Enter vehicle number: ");
    scanf("%s", num);

    for (int i = 0; i < MAX; i++) {

        if (occupied[i] && strcmp(parking[i].number, num) == 0) {

            printf("\nVehicle Found\n");
            printf("Slot : %d\n", i);
            printf("Type : %s\n", parking[i].type);

            return;
        }
    }

    printf("Vehicle not found.\n");
}

void showStats() {

    int cars = 0, bikes = 0, occupiedSlots = 0;

    for (int i = 0; i < MAX; i++) {

        if (occupied[i]) {

            occupiedSlots++;

            if (strcmp(parking[i].type, "Car") == 0 ||
                strcmp(parking[i].type, "car") == 0)
                cars++;
            else
                bikes++;
        }
    }

    printf("\n----- Statistics -----\n");

    printf("Cars parked     : %d\n", cars);
    printf("Bikes parked    : %d\n", bikes);
    printf("Occupied slots  : %d\n", occupiedSlots);
    printf("Available slots : %d\n", MAX - occupiedSlots);
    printf("Revenue         : %d\n", totalMoney);
}

int main() {

    loadParkingData();

    int ch;

    while (1) {

        printf("\n===== PARKING MANAGER =====\n");
        printf("1. Park Vehicle\n");
        printf("2. Remove Vehicle\n");
        printf("3. Show Vehicles\n");
        printf("4. Search Vehicle\n");
        printf("5. Show Statistics\n");
        printf("6. Show Revenue\n");
        printf("7. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {

        case 1:
            parkVehicle();
            break;

        case 2:
            removeVehicle();
            break;

        case 3:
            showVehicles();
            break;

        case 4:
            searchVehicle();
            break;

        case 5:
            showStats();
            break;

        case 6:
            printf("Total Revenue = %d\n", totalMoney);
            break;

        case 7:
            saveParkingData();
            return 0;

        default:
            printf("Invalid choice.\n");
        }
    }
}