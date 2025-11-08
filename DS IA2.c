#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 50
#define DIAG_LEN 100
#define MAX_STACK 100
#define MAX_QUEUE 100

typedef struct Patient
{
    int id;
    char name[NAME_LEN];
    int age;
    char gender;
    char diagnosis[DIAG_LEN];
    struct Patient *next;
} Patient;

Patient *head = NULL;



Patient *stack[MAX_STACK];
int top = -1;

int queue[MAX_QUEUE];
int front = 0, rear = 0;

Patient* create_patient(int id, char *name, int age, char gender, char *diag) {
    Patient *p = (Patient*)malloc(sizeof(Patient));
    p->id = id;
    strcpy(p->name, name);
    p->age = age;
    p->gender = gender;
    strcpy(p->diagnosis, diag);
    p->next = NULL;
    return p;
}

void add_patient() {
    int id, age;
    char name[NAME_LEN];
    char gender;
    char diag[DIAG_LEN];

    printf("\n=== Add New Patient ===\n");
    printf("Enter Patient ID: ");
    scanf("%d", &id);
    getchar();

    printf("Enter Patient Name: ");
    fgets(name, NAME_LEN, stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter Age: ");
    scanf("%d", &age);
    getchar();

    printf("Enter Gender (M/F): ");
    scanf("%c", &gender);
    getchar();

    printf("Enter Diagnosis: ");
    fgets(diag, DIAG_LEN, stdin);
    diag[strcspn(diag, "\n")] = 0;

    Patient *p = create_patient(id, name, age, gender, diag);

    if (!head) head = p;
    else
        {
        Patient *temp = head;
        while (temp->next) temp = temp->next;
        temp->next = p;
    }

    if (top < MAX_STACK-1) stack[++top] = p;

    printf("\n Patient '%s' successfully registered!\n", name);
}

void display_patients()
 {
    if (!head)
        {
        printf("\n No patient records found.\n");
        return;
    }

    printf("\n=== Patient Records ===\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("| %-5s | %-20s | %-5s | %-6s | %-25s |\n", "ID", "Name", "Age", "Gender", "Diagnosis");
    printf("--------------------------------------------------------------------------------\n");

    Patient *temp = head;
    while (temp)
        {
        printf("| %-5d | %-20s | %-5d | %-6c | %-25s |\n",
               temp->id, temp->name, temp->age, temp->gender, temp->diagnosis);
        temp = temp->next;
    }
    printf("--------------------------------------------------------------------------------\n");
}

void undo_patient()
{
    if (top < 0) {
        printf("\n No patient to undo.\n");
        return;
    }
    Patient *p = stack[top--];
    if (head == p) head = head->next;
    else {
        Patient *temp = head;
        while (temp->next != p) temp = temp->next;
        temp->next = p->next;
    }
    printf("\n  Last patient '%s' entry has been removed.\n", p->name);
    free(p);
}

void search_patient()
{
    if (!head) {
        printf("\n No patient records found.\n");
        return;
    }
    int id;
    printf("Enter patient ID to search: ");
    scanf("%d", &id);
    getchar();

    Patient *temp = head;
    while (temp)
        {
        if (temp->id == id)
         {
            printf("\n Patient Found:\n");
            printf("ID: %d | Name: %s | Age: %d | Gender: %c | Diagnosis: %s\n",
                   temp->id, temp->name, temp->age, temp->gender, temp->diagnosis);
            return;
        }
        temp = temp->next;
    }
    printf("\n Patient with ID %d not found.\n", id);
}

void update_patient()
 {
    if (!head)
        {
        printf("\n No patient records found.\n");
        return;
    }
    int id;
    printf("Enter patient ID to update: ");
    scanf("%d", &id);
    getchar(); // clear newline

    Patient *temp = head;
    while (temp)
        {
        if (temp->id == id)
        {
            char name[NAME_LEN], diag[DIAG_LEN];
            int age;
            char gender;

            printf("Enter new Name: ");
            fgets(name, NAME_LEN, stdin);
            name[strcspn(name, "\n")] = 0;

            printf("Enter new Age: ");
            scanf("%d", &age);
            getchar();

            printf("Enter new Gender(M/F): ");
            scanf("%c", &gender);
            getchar();

            printf("Enter new Diagnosis: ");
            fgets(diag, DIAG_LEN, stdin);
            diag[strcspn(diag, "\n")] = 0;

            strcpy(temp->name, name);
            temp->age = age;
            temp->gender = gender;
            strcpy(temp->diagnosis, diag);

            printf("\n Patient '%s' updated successfully!\n", name);
            return;
        }
        temp = temp->next;
    }
    printf("\n Patient with ID %d not found.\n", id);
}

void delete_patient()
 {
    if (!head)
        {
        printf("\n No patient records found.\n");
        return;
    }
    int id;
    printf("Enter patient ID to delete: ");
    scanf("%d", &id);
    getchar();

    Patient *temp = head;
    Patient *prev = NULL;
    while (temp)
        {
        if (temp->id == id)
         {
            if (!prev) head = temp->next;
            else prev->next = temp->next;
            printf("\n  Patient '%s' deleted successfully!\n", temp->name);
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("\n Patient with ID %d not found.\n", id);
}

void add_appointment()
{
    int id;
    printf("Enter patient ID for appointment: ");
    scanf("%d", &id);
    getchar();


    Patient *temp = head;
    while (temp) {
        if (temp->id == id) break;
        temp = temp->next;
    }
    if (!temp) {
        printf("\n No patient with ID %d found. Please register first.\n", id);
        return;
    }

    if ((rear+1)%MAX_QUEUE == front) {
        printf("\n  Appointment queue is full!\n");
        return;
    }
    queue[rear] = id;
    rear = (rear+1)%MAX_QUEUE;
    printf("\n Appointment scheduled for '%s' (ID: %d)\n", temp->name, id);
}

void display_appointments()
{
    if (front == rear) {
        printf("\n No appointments scheduled.\n");
        return;
    }

    printf("\n=== Appointment Queue ===\n");
    printf("-------------------------------\n");
    printf("| %-12s | %-12s |\n", "Appointment#", "Patient ID");
    printf("-------------------------------\n");

    int i = front, count = 1;
    while (i != rear) {
        printf("| %-12d | %-12d |\n", count, queue[i]);
        i = (i+1)%MAX_QUEUE;
        count++;
    }
    printf("-------------------------------\n");
}

void menu()
 {
    int choice;
    do {
        printf("\n=== HEALTH TRACK SYSTEM ===\n");
        printf("1. Add Patient\n");
        printf("2. Display Patients\n");
        printf("3. Undo Last Patient\n");
        printf("4. Search Patient\n");
        printf("5. Update Patient\n");
        printf("6. Delete Patient\n");
        printf("7. Add Appointment\n");
        printf("8. Display Appointments\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch(choice)
        {
            case 1: add_patient(); break;
            case 2: display_patients(); break;
            case 3: undo_patient(); break;
            case 4: search_patient(); break;
            case 5: update_patient(); break;
            case 6: delete_patient(); break;
            case 7: add_appointment(); break;
            case 8: display_appointments(); break;
            case 9: printf("\n Exiting the Health Track system. Thank you!\n"); break;
            default: printf("\n Invalid choice! Please try again.\n"); break;
        }
    } while(choice != 9);
}

int main()
{
    printf(" Welcome to the Health Track – Patient Record System!\n");
    menu();
    return 0;
}