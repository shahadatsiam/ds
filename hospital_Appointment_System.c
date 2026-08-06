#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50
#define MAX_DISEASE 100
#define MAX_SPECIALITY 50
#define MAX_HEAP 100

typedef struct Patient
{
    int id;
    char name[MAX_NAME];
    int age;
    char disease[MAX_DISEASE];
    int priority;
    struct Patient *next;
} Patient;

typedef struct Doctor
{
    int id;
    char name[MAX_NAME];
    char speciality[MAX_SPECIALITY];
    struct Doctor *left;
    struct Doctor *right;
} Doctor;

typedef struct Appointment
{
    int patientID;
    char date[20];
    char time[20];
    struct Appointment *next;
} Appointment;

/* Global Variables */

Patient *front = NULL;
Patient *rear = NULL;

Doctor *root = NULL;

Appointment *appointmentHead = NULL;

Patient *heap[MAX_HEAP];
int heapSize = 0;

/* Login */

char username[20] = "admin";
char password[20] = "admin1234";

Patient *createPatient(int id, char name[], int age, char disease[], int priority)
{
    Patient *newPatient = (Patient *)malloc(sizeof(Patient));

    newPatient->id = id;
    strcpy(newPatient->name, name);
    newPatient->age = age;
    strcpy(newPatient->disease, disease);
    newPatient->priority = priority;
    newPatient->next = NULL;

    return newPatient;
}

Doctor *createDoctor(int id, char name[], char speciality[])
{
    Doctor *newDoctor = (Doctor *)malloc(sizeof(Doctor));

    newDoctor->id = id;
    strcpy(newDoctor->name, name);
    strcpy(newDoctor->speciality, speciality);

    newDoctor->left = NULL;
    newDoctor->right = NULL;

    return newDoctor;
}
/*
    QUEUE FUNCTIONS
*/

void enqueue(Patient *newPatient)
{
    if (front == NULL)
    {
        front = rear = newPatient;
    }
    else
    {
        rear->next = newPatient;
        rear = newPatient;
    }
}

Patient *dequeue()
{
    if (front == NULL)
        return NULL;

    Patient *temp = front;

    front = front->next;

    if (front == NULL)
        rear = NULL;

    temp->next = NULL;

    return temp;
}

void addPatient()
{
    int id, age;
    char name[MAX_NAME];
    char disease[MAX_DISEASE];

    printf("\nEnter Patient ID: ");
    scanf("%d", &id);

    printf("Enter Patient Name: ");
    scanf(" %[^\n]", name);

    printf("Enter Age: ");
    scanf("%d", &age);

    printf("Enter Disease: ");
    scanf(" %[^\n]", disease);

    Patient *newPatient =
        createPatient(id, name, age, disease, 0);

    enqueue(newPatient);

    printf("\nPatient Added Successfully.\n");
}

void displayPatients()
{
    Patient *temp = front;

    if (temp == NULL)
    {
        printf("\nNo Patient Found.\n");
        return;
    }

    printf("\nPatient List\n");

    while (temp != NULL)
    {
        printf("\nID        : %d", temp->id);
        printf("\nName      : %s", temp->name);
        printf("\nAge       : %d", temp->age);
        printf("\nDisease   : %s", temp->disease);

        if (temp->priority)
            printf("\nPriority  : Emergency");
        else
            printf("\nPriority  : Normal");

        printf("\n");

        temp = temp->next;
    }
}

void completeAppointment()
{
    Patient *patient = dequeue();

    if (patient == NULL)
    {
        printf("\nNo Patient Available.\n");
        return;
    }

    printf("\nAppointment Completed Successfully.\n");
    printf("Patient Name : %s\n", patient->name);

    free(patient);
}
/*
    PATIENT OPERATIONS
*/

Patient *searchPatient(int id)
{
    Patient *temp = front;

    while (temp != NULL)
    {
        if (temp->id == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

void searchPatientMenu()
{
    int id;

    printf("\nEnter Patient ID: ");
    scanf("%d", &id);

    Patient *patient = searchPatient(id);

    if (patient == NULL)
    {
        printf("\nPatient Not Found!\n");
        return;
    }

    printf("\nPatient Details \n");
    printf("ID        : %d\n", patient->id);
    printf("Name      : %s\n", patient->name);
    printf("Age       : %d\n", patient->age);
    printf("Disease   : %s\n", patient->disease);

    if (patient->priority)
        printf("Priority  : Emergency\n");
    else
        printf("Priority  : Normal\n");
}

void updatePatient()
{
    int id;

    printf("\nEnter Patient ID: ");
    scanf("%d", &id);

    Patient *patient = searchPatient(id);

    if (patient == NULL)
    {
        printf("\nPatient Not Found!\n");
        return;
    }

    printf("Enter New Name: ");
    scanf(" %[^\n]", patient->name);

    printf("Enter New Age: ");
    scanf("%d", &patient->age);

    printf("Enter New Disease: ");
    scanf(" %[^\n]", patient->disease);

    printf("\nPatient Updated Successfully.\n");
}

void deletePatient()
{
    int id;

    printf("\nEnter Patient ID: ");
    scanf("%d", &id);

    Patient *temp = front;
    Patient *prev = NULL;

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            if (prev == NULL)
            {
                front = temp->next;

                if (front == NULL)
                    rear = NULL;
            }
            else
            {
                prev->next = temp->next;

                if (temp == rear)
                    rear = prev;
            }

            free(temp);

            printf("\nPatient Deleted Successfully.\n");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("\nPatient Not Found.\n");
}
/*
    DOCTOR BST FUNCTIONS
*/

Doctor *insertDoctor(Doctor *root, int id, char name[], char speciality[])
{
    if (root == NULL)
        return createDoctor(id, name, speciality);

    if (id < root->id)
        root->left = insertDoctor(root->left, id, name, speciality);

    else if (id > root->id)
        root->right = insertDoctor(root->right, id, name, speciality);

    return root;
}

void addDoctor()
{
    int id;
    char name[MAX_NAME];
    char speciality[MAX_SPECIALITY];

    printf("\nEnter Doctor ID: ");
    scanf("%d", &id);

    printf("Enter Doctor Name: ");
    scanf(" %[^\n]", name);

    printf("Enter Speciality: ");
    scanf(" %[^\n]", speciality);

    root = insertDoctor(root, id, name, speciality);

    printf("\nDoctor Added Successfully.\n");
}

Doctor *searchDoctor(Doctor *root, int id)
{
    if (root == NULL)
        return NULL;

    if (root->id == id)
        return root;

    if (id < root->id)
        return searchDoctor(root->left, id);

    return searchDoctor(root->right, id);
}

void searchDoctorMenu()
{
    int id;

    printf("\nEnter Doctor ID: ");
    scanf("%d", &id);

    Doctor *doctor = searchDoctor(root, id);

    if (doctor == NULL)
    {
        printf("\nDoctor Not Found!\n");
        return;
    }

    printf("\n Doctor Details\n");
    printf("ID          : %d\n", doctor->id);
    printf("Name        : %s\n", doctor->name);
    printf("Speciality  : %s\n", doctor->speciality);
}

void displayDoctors(Doctor *root)
{
    if (root == NULL)
        return;

    displayDoctors(root->left);

    printf("\nDoctor ID   : %d\n", root->id);
    printf("Name        : %s\n", root->name);
    printf("Speciality  : %s\n", root->speciality);
    printf("\n");

    displayDoctors(root->right);
}

Doctor *findMinDoctor(Doctor *root)
{
    while (root->left != NULL)
        root = root->left;

    return root;
}

Doctor *deleteDoctor(Doctor *root, int id)
{
    if (root == NULL)
        return NULL;

    if (id < root->id)
        root->left = deleteDoctor(root->left, id);

    else if (id > root->id)
        root->right = deleteDoctor(root->right, id);

    else
    {
        if (root->left == NULL)
        {
            Doctor *temp = root->right;
            free(root);
            return temp;
        }

        if (root->right == NULL)
        {
            Doctor *temp = root->left;
            free(root);
            return temp;
        }

        Doctor *temp = findMinDoctor(root->right);

        root->id = temp->id;
        strcpy(root->name, temp->name);
        strcpy(root->speciality, temp->speciality);

        root->right = deleteDoctor(root->right, temp->id);
    }

    return root;
}

void removeDoctor()
{
    int id;

    printf("\nEnter Doctor ID: ");
    scanf("%d", &id);

    root = deleteDoctor(root, id);

    printf("\nDoctor Deleted Successfully.\n");
}
/*
    PRIORITY QUEUE (HEAP)
*/

void swapPatients(Patient **a, Patient **b)
{
    Patient *temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        if (heap[parent]->priority >= heap[index]->priority)
            break;

        swapPatients(&heap[parent], &heap[index]);

        index = parent;
    }
}

void heapifyDown(int index)
{
    int largest = index;

    while (1)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        largest = index;

        if (left < heapSize &&
            heap[left]->priority > heap[largest]->priority)
            largest = left;

        if (right < heapSize &&
            heap[right]->priority > heap[largest]->priority)
            largest = right;

        if (largest == index)
            break;

        swapPatients(&heap[index], &heap[largest]);

        index = largest;
    }
}

void addEmergencyPatient()
{
    int id, age;
    char name[MAX_NAME];
    char disease[MAX_DISEASE];

    printf("\nEnter Patient ID: ");
    scanf("%d", &id);

    printf("Enter Patient Name: ");
    scanf(" %[^\n]", name);

    printf("Enter Age: ");
    scanf("%d", &age);

    printf("Enter Disease: ");
    scanf(" %[^\n]", disease);

    Patient *newPatient =
        createPatient(id, name, age, disease, 10);

    heap[heapSize] = newPatient;

    heapifyUp(heapSize);

    heapSize++;

    printf("\nEmergency Patient Added Successfully.\n");
}

Patient *removeEmergencyPatient()
{
    if (heapSize == 0)
        return NULL;

    Patient *patient = heap[0];

    heap[0] = heap[heapSize - 1];

    heapSize--;

    heapifyDown(0);

    return patient;
}

void displayEmergencyPatients()
{
    if (heapSize == 0)
    {
        printf("\nNo Emergency Patient.\n");
        return;
    }

    printf("\n Emergency Patients\n");

    for (int i = 0; i < heapSize; i++)
    {
        printf("\nID       : %d", heap[i]->id);
        printf("\nName     : %s", heap[i]->name);
        printf("\nAge      : %d", heap[i]->age);
        printf("\nDisease  : %s", heap[i]->disease);
        printf("\nPriority : %d", heap[i]->priority);
        printf("\n");
    }
}
/*
      LOGIN SYSTEM
*/

int login()
{
    char user[20];
    char pass[20];

    printf("\nLOGIN\n");

    printf("Username : ");
    scanf("%s", user);

    printf("Password : ");
    scanf("%s", pass);

    if (strcmp(user, username) == 0 &&
        strcmp(pass, password) == 0)
    {
        printf("\nLogin Successful!\n");
        return 1;
    }

    printf("\nInvalid Username or Password!\n");

    return 0;
}

/*
      SAVE PATIENTS
*/

void savePatients()
{
    FILE *fp = fopen("patients.txt", "w");

    if (fp == NULL)
    {
        printf("File Error!\n");
        return;
    }

    Patient *temp = front;

    while (temp != NULL)
    {
        fprintf(fp, "%d\n", temp->id);
        fprintf(fp, "%s\n", temp->name);
        fprintf(fp, "%d\n", temp->age);
        fprintf(fp, "%s\n", temp->disease);
        fprintf(fp, "%d\n", temp->priority);

        temp = temp->next;
    }

    fclose(fp);

    printf("\nPatient Data Saved Successfully.\n");
}

/*
      LOAD PATIENTS
*/

void loadPatients()
{
    FILE *fp = fopen("patients.txt", "r");

    if (fp == NULL)
        return;

    int id, age, priority;
    char name[MAX_NAME];
    char disease[MAX_DISEASE];

    while (fscanf(fp, "%d\n", &id) == 1)
    {
        fgets(name, sizeof(name), fp);
        name[strcspn(name, "\n")] = '\0';

        fscanf(fp, "%d\n", &age);

        fgets(disease, sizeof(disease), fp);
        disease[strcspn(disease, "\n")] = '\0';

        fscanf(fp, "%d\n", &priority);

        Patient *patient =
            createPatient(id, name, age, disease, priority);

        enqueue(patient);
    }

    fclose(fp);
}

/*
        STATISTICS
*/

void showStatistics()
{
    int total = 0;
    int emergency = heapSize;

    Patient *temp = front;

    while (temp != NULL)
    {
        total++;
        temp = temp->next;
    }

    printf("\nStatistics\n");

    printf("Normal Patients    : %d\n", total);
    printf("Emergency Patients : %d\n", emergency);
    printf("Total Patients     : %d\n",
           total + emergency);
}
/*
    APPOINTMENT MODULE
*/

void addAppointment()
{
    Appointment *newAppointment =
        (Appointment *)malloc(sizeof(Appointment));

    printf("\nEnter Patient ID : ");
    scanf("%d", &newAppointment->patientID);

    printf("Enter Date (DD/MM/YYYY) : ");
    scanf("%s", newAppointment->date);

    printf("Enter Time (HH:MM) : ");
    scanf("%s", newAppointment->time);

    newAppointment->next = appointmentHead;
    appointmentHead = newAppointment;

    printf("\nAppointment Added Successfully.\n");
}

void displayAppointments()
{
    Appointment *temp = appointmentHead;

    if (temp == NULL)
    {
        printf("\nNo Appointment Found.\n");
        return;
    }

    printf("\n Appointment List \n");

    while (temp != NULL)
    {
        printf("Patient ID : %d\n", temp->patientID);
        printf("Date       : %s\n", temp->date);
        printf("Time       : %s\n", temp->time);
        printf("\n");

        temp = temp->next;
    }
}

/*
        MAIN MENU
*/

void menu()
{
    printf("\n\n");
    printf(" Hospital Appointment System\n");
    printf("\n");
    printf("1. Add Patient\n");
    printf("2. View Patients\n");
    printf("3. Search Patient\n");
    printf("4. Update Patient\n");
    printf("5. Delete Patient\n");
    printf("6. Complete Appointment\n");
    printf("7. Add Emergency Patient\n");
    printf("8. View Emergency Patients\n");
    printf("9. Add Doctor\n");
    printf("10. Search Doctor\n");
    printf("11. View Doctors\n");
    printf("12. Delete Doctor\n");
    printf("13. Add Appointment\n");
    printf("14. View Appointments\n");
    printf("15. Show Statistics\n");
    printf("16. Save Patients\n");
    printf("17. Exit\n");
    printf("Enter Choice : ");
}

int main()
{
    int choice;

    if (!login())
        return 0;

    loadPatients();

    while (1)
    {
        menu();

        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addPatient();
            break;
        case 2:
            displayPatients();
            break;
        case 3:
            searchPatientMenu();
            break;
        case 4:
            updatePatient();
            break;
        case 5:
            deletePatient();
            break;
        case 6:
            completeAppointment();
            break;
        case 7:
            addEmergencyPatient();
            break;
        case 8:
            displayEmergencyPatients();
            break;
        case 9:
            addDoctor();
            break;
        case 10:
            searchDoctorMenu();
            break;
        case 11:
            displayDoctors(root);
            break;
        case 12:
            removeDoctor();
            break;
        case 13:
            addAppointment();
            break;
        case 14:
            displayAppointments();
            break;
        case 15:
            showStatistics();
            break;
        case 16:
            savePatients();
            break;

        case 17:
            savePatients();
            printf("\nThank You.\n");
            exit(0);

        default:
            printf("\nInvalid Choice.\n");
        }
    }

    return 0;
}