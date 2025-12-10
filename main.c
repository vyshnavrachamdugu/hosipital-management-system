#include <stdio.h>
#include <string.h>

#define MAX 50

struct Patient {
    char name[50];
    int age;
    char problem[100];
    int isEmergency;   // 0 = normal, 1 = emergency
};

struct Patient queue[MAX];
int front = 0, rear = -1, count = 0;

// ------------ QUEUE CONDITION CHECKS -------------
int isFull()  { return count == MAX; }
int isEmpty() { return count == 0; }

// ------------ FILE SAVE (ENTIRE QUEUE) -----------
void saveQueueToFile() {
    FILE *fp = fopen("patients.txt", "w");
    if (!fp) {
        printf("\nError opening patients.txt for writing!\n");
        return;
    }

    int i = front;
    for (int c = 0; c < count; c++) {
        struct Patient p = queue[i];
        if (p.isEmergency)
            fprintf(fp, "EMERGENCY, %s, %d, %s\n", p.name, p.age, p.problem);
        else
            fprintf(fp, "NORMAL, %s, %d, %s\n", p.name, p.age, p.problem);
        i = (i + 1) % MAX;
    }

    fclose(fp);
}

// ------------ ADD NORMAL PATIENT -----------------
void addPatient() {
    if (isFull()) {
        printf("\nQueue is Full! Cannot add more patients.\n");
        return;
    }

    struct Patient p;
    p.isEmergency = 0;

    printf("\nEnter Patient Name: ");
    scanf(" %[^\n]", p.name);

    printf("Enter Age: ");
    scanf("%d", &p.age);

    printf("Enter Problem: ");
    scanf(" %[^\n]", p.problem);

    rear = (rear + 1) % MAX;
    queue[rear] = p;
    count++;

    saveQueueToFile();

    printf("\nPatient added to queue successfully!\n");
}

// ------------ ADD EMERGENCY PATIENT --------------
void addEmergencyPatient() {
    if (isFull()) {
        printf("\nQueue Full! Cannot add emergency patient.\n");
        return;
    }

    struct Patient p;
    p.isEmergency = 1;

    printf("\nEnter Emergency Patient Name: ");
    scanf(" %[^\n]", p.name);

    printf("Enter Age: ");
    scanf("%d", &p.age);

    printf("Enter Problem: ");
    scanf(" %[^\n]", p.problem);

    front = (front - 1 + MAX) % MAX; // move front backwards (circular)
    queue[front] = p;
    count++;

    saveQueueToFile();

    printf("\nEmergency patient added at FRONT of queue!\n");
}

// ------------ CALL NEXT PATIENT (DEQUEUE) --------
void callNextPatient() {
    if (isEmpty()) {
        printf("\nNo patients waiting.\n");
        return;
    }

    struct Patient p = queue[front];
    front = (front + 1) % MAX;
    count--;

    saveQueueToFile();

    printf("\n===== CALLING NEXT PATIENT =====\n");
    printf("Type: %s\n", p.isEmergency ? "EMERGENCY" : "NORMAL");
    printf("Name: %s\n", p.name);
    printf("Age: %d\n", p.age);
    printf("Problem: %s\n", p.problem);
}

// ------------ DISPLAY CURRENT QUEUE --------------
void displayQueue() {
    if (isEmpty()) {
        printf("\nNo patients waiting.\n");
        return;
    }

    printf("\n===== CURRENT WAITING PATIENTS =====\n");
    int i = front;
    for (int c = 0; c < count; c++) {
        struct Patient p = queue[i];
        printf("%2d) [%s] %s | Age: %d | Problem: %s\n",
               c + 1,
               p.isEmergency ? "EMERGENCY" : "NORMAL",
               p.name,
               p.age,
               p.problem);
        i = (i + 1) % MAX;
    }
}

// ------------ UPDATE PATIENT DETAILS -------------
void updatePatient() {
    if (isEmpty()) {
        printf("\nNo patients to update.\n");
        return;
    }

    char searchName[50];
    printf("\nEnter patient name to update: ");
    scanf(" %[^\n]", searchName);

    int i = front;
    int found = 0;

    for (int c = 0; c < count; c++) {
        if (strcmp(queue[i].name, searchName) == 0) {
            found = 1;
            printf("\nPatient found:\n");
            printf("Current Name   : %s\n", queue[i].name);
            printf("Current Age    : %d\n", queue[i].age);
            printf("Current Problem: %s\n", queue[i].problem);

            printf("\nEnter NEW Name (or press Enter to keep same):\n");
            printf("(Just type again, simple version)\n");
            printf("New Name: ");
            scanf(" %[^\n]", queue[i].name);

            printf("New Age: ");
            scanf("%d", &queue[i].age);

            printf("New Problem: ");
            scanf(" %[^\n]", queue[i].problem);

            printf("\nPatient details updated successfully!\n");
            break;
        }
        i = (i + 1) % MAX;
    }

    if (!found) {
        printf("\nPatient with name '%s' not found in queue.\n", searchName);
    } else {
        saveQueueToFile(); // rewrite file with updated data
    }
}

// ------------ DISPLAY ALL FROM FILE --------------
void displayAllFromFile() {
    FILE *fp = fopen("patients.txt", "r");
    if (!fp) {
        printf("\npatients.txt not found or no data saved yet.\n");
        return;
    }

    char line[256];
    int lineNo = 1;

    printf("\n===== ALL PATIENTS FROM FILE (WITH UPDATES) =====\n");
    while (fgets(line, sizeof(line), fp)) {
        printf("%2d) %s", lineNo++, line);
    }

    if (lineNo == 1)
        printf("No data in file.\n");

    fclose(fp);
}

// ------------------- MAIN FUNCTION ----------------
int main() {
    int choice;

    while (1) {
        printf("\n===== HOSPITAL PATIENT QUEUE SYSTEM =====\n");
        printf("1. Add Patient\n");
        printf("2. Add Emergency Patient\n");
        printf("3. Call Next Patient\n");
        printf("4. Display Waiting Queue\n");
        printf("5. Update Patient Details\n");
        printf("6. Display All Patients from File\n");
        printf("7. Exit\n");
        printf("Enter Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Please enter a number.\n");
            while (getchar() != '\n'); // clear buffer
            continue;
        }

        switch (choice) {
            case 1: addPatient(); break;
            case 2: addEmergencyPatient(); break;
            case 3: callNextPatient(); break;
            case 4: displayQueue(); break;
            case 5: updatePatient(); break;
            case 6: displayAllFromFile(); break;
            case 7:
                printf("\nExiting program...\n");
                return 0;
            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }
}
