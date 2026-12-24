#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATIENTS 100
#define MAX_EMERGENCY 100
#define MAX_APPOINTMENTS 100
#define NAME_SIZE 50
#define GENDER_SIZE 15
#define DOB_SIZE 16
#define PHONE_SIZE 20
#define EMAIL_SIZE 80
#define BLOOD_SIZE 8
#define DEPT_SIZE 40
#define ADDRESS_SIZE 150
#define PROBLEM_SIZE 100
#define CONDITION_SIZE 150
#define ALLERGY_SIZE 100
#define HISTORY_SIZE 200
#define OUTPUT_SIZE 512

/* =========================================
   PATIENT STRUCTURE - LINKED LIST
   ========================================= */

typedef struct Patient {
    int id, age;

    char name[NAME_SIZE];
    char gender[GENDER_SIZE];
    char dob[DOB_SIZE];
    char phone[PHONE_SIZE];
    char email[EMAIL_SIZE];
    char bloodGroup[BLOOD_SIZE];
    char emergencyContact[PHONE_SIZE];
    char department[DEPT_SIZE];
    char doctor[NAME_SIZE];
    char address[ADDRESS_SIZE];
    char problem[PROBLEM_SIZE];
    char medicalConditions[CONDITION_SIZE];
    char allergies[ALLERGY_SIZE];
    char medicalHistory[HISTORY_SIZE];

    struct Patient *next;
} Patient;

/* =========================================
   BINARY SEARCH TREE STRUCTURE
   ========================================= */

typedef struct TreeNode {
    Patient *patient;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

/* =========================================
   PRIORITY QUEUE - MAX HEAP
   ========================================= */

typedef struct {
    int id;
    int severity;
    char name[NAME_SIZE];
    char problem[PROBLEM_SIZE];
} Emergency;

/* =========================================
   CIRCULAR QUEUE STRUCTURE
   ========================================= */

typedef struct {
    int id;
    char name[NAME_SIZE];
} Appointment;

/* =========================================
   GLOBAL VARIABLES
   ========================================= */

static Patient *head = NULL;
static Patient *tail = NULL;

static Patient *patientPool[MAX_PATIENTS];
static Patient *sortedPatients[MAX_PATIENTS];

static int totalPatients = 0;
static int nextID = 111;

static TreeNode *root = NULL;

static Emergency emergencyHeap[MAX_EMERGENCY];
static int emergencyCount = 0;

static Appointment appointmentQueue[MAX_APPOINTMENTS];

static int front = 0;
static int rear = -1;
static int appointmentCount = 0;

static Patient *searchResult = NULL;

static char outputText[OUTPUT_SIZE];

/* =========================================
   COPY TEXT SAFELY
   ========================================= */

static void copyText(
    char *dest,
    size_t size,
    const char *src
) {
    snprintf(dest, size, "%s", src ? src : "");
}

/* =========================================
   CREATE PATIENT
   ========================================= */

static Patient *createPatient(
    int id,
    int age,
    const char *name,
    const char *gender,
    const char *dob,
    const char *phone,
    const char *email,
    const char *bloodGroup,
    const char *emergencyContact,
    const char *department,
    const char *doctor,
    const char *address,
    const char *problem,
    const char *medicalConditions,
    const char *allergies,
    const char *medicalHistory
) {
    Patient *p = (Patient *)calloc(1, sizeof(Patient));

    if (p == NULL) {
        return NULL;
    }

    p->id = id;
    p->age = age;

    copyText(p->name, sizeof(p->name), name);
    copyText(p->gender, sizeof(p->gender), gender);
    copyText(p->dob, sizeof(p->dob), dob);
    copyText(p->phone, sizeof(p->phone), phone);
    copyText(p->email, sizeof(p->email), email);
    copyText(p->bloodGroup, sizeof(p->bloodGroup), bloodGroup);
    copyText(p->emergencyContact, sizeof(p->emergencyContact), emergencyContact);
    copyText(p->department, sizeof(p->department), department);
    copyText(p->doctor, sizeof(p->doctor), doctor);
    copyText(p->address, sizeof(p->address), address);
    copyText(p->problem, sizeof(p->problem), problem);
    copyText(p->medicalConditions, sizeof(p->medicalConditions), medicalConditions);
    copyText(p->allergies, sizeof(p->allergies), allergies);
    copyText(p->medicalHistory, sizeof(p->medicalHistory), medicalHistory);

    return p;
}

/* =========================================
   1. LINKED LIST
   PATIENT RECORD MANAGEMENT
   ========================================= */

static int insertPatient(Patient *p) {

    if (p == NULL || totalPatients >= MAX_PATIENTS) {
        return 0;
    }

    if (head == NULL) {
        head = tail = p;
    } else {
        tail->next = p;
        tail = p;
    }

    patientPool[totalPatients++] = p;

    if (p->id >= nextID) {
        nextID = p->id + 1;
    }

    return 1;
}

/* =========================================
   PATIENT FIELD ACCESS
   ========================================= */

static const char *patientField(Patient *p, int field) {

    if (p == NULL) {
        return "";
    }

    switch (field) {

        case 0: return p->name;
        case 1: return p->gender;
        case 2: return p->dob;
        case 3: return p->phone;
        case 4: return p->email;
        case 5: return p->bloodGroup;
        case 6: return p->emergencyContact;
        case 7: return p->department;
        case 8: return p->doctor;
        case 9: return p->address;
        case 10: return p->problem;
        case 11: return p->medicalConditions;
        case 12: return p->allergies;
        case 13: return p->medicalHistory;

        default:
            return "";
    }
}

/* =========================================
   GET PATIENT RECORDS
   ========================================= */

int getPatientCount(void) {
    return totalPatients;
}

int getPatientId(int index) {

    if (index < 0 || index >= totalPatients) {
        return -1;
    }

    return patientPool[index]->id;
}

int getPatientAge(int index) {

    if (index < 0 || index >= totalPatients) {
        return -1;
    }

    return patientPool[index]->age;
}

const char *getPatientText(int index, int field) {

    if (index < 0 || index >= totalPatients) {
        return "";
    }

    return patientField(patientPool[index], field);
}

/* =========================================
   2. BINARY SEARCH TREE
   PATIENT SEARCH
   ========================================= */

static TreeNode *createTreeNode(Patient *p) {

    TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));

    if (node == NULL) {
        return NULL;
    }

    node->patient = p;
    node->left = NULL;
    node->right = NULL;

    return node;
}

static TreeNode *insertBST(TreeNode *node, Patient *p) {

    if (node == NULL) {
        return createTreeNode(p);
    }

    if (p->id < node->patient->id) {

        TreeNode *child = insertBST(node->left, p);

        if (child != NULL) {
            node->left = child;
        }

    } else if (p->id > node->patient->id) {

        TreeNode *child = insertBST(node->right, p);

        if (child != NULL) {
            node->right = child;
        }
    }

    return node;
}

static Patient *searchBST(TreeNode *node, int id) {

    if (node == NULL) {
        return NULL;
    }

    if (id == node->patient->id) {
        return node->patient;
    }

    if (id < node->patient->id) {
        return searchBST(node->left, id);
    }

    return searchBST(node->right, id);
}

static void rebuildBST(void) {

    root = NULL;

    Patient *temp = head;

    while (temp != NULL) {

        root = insertBST(root, temp);

        temp = temp->next;
    }
}

/* =========================================
   SEARCH PATIENT DETAILS
   ========================================= */

int getSearchPatientId(int id) {

    searchResult = searchBST(root, id);

    return searchResult ? searchResult->id : -1;
}

int getSearchPatientAge(int id) {

    if (!searchResult || searchResult->id != id) {
        searchResult = searchBST(root, id);
    }

    return searchResult ? searchResult->age : -1;
}

const char *getSearchPatientText(int id, int field) {

    if (!searchResult || searchResult->id != id) {
        searchResult = searchBST(root, id);
    }

    return patientField(searchResult, field);
}

/* =========================================
   PATIENT REGISTRATION
   ========================================= */

int registerPatient(
    const char *name,
    int age,
    const char *gender,
    const char *dob,
    const char *phone,
    const char *email,
    const char *bloodGroup,
    const char *emergencyContact,
    const char *department,
    const char *doctor,
    const char *address,
    const char *problem,
    const char *medicalConditions,
    const char *allergies,
    const char *medicalHistory
) {

    if (totalPatients >= MAX_PATIENTS ||
        age < 1 || age > 120 ||
        name == NULL || *name == '\0') {

        return -1;
    }

    Patient *p = createPatient(
        nextID,
        age,
        name,
        gender,
        dob,
        phone,
        email,
        bloodGroup,
        emergencyContact,
        department,
        doctor,
        address,
        problem,
        medicalConditions,
        allergies,
        medicalHistory
    );

    if (p == NULL) {
        return -1;
    }

    if (!insertPatient(p)) {
        free(p);
        return -1;
    }

    root = insertBST(root, p);

    return p->id;
}

/* =========================================
   3. PRIORITY QUEUE USING MAX HEAP
   EMERGENCY MANAGEMENT
   ========================================= */

static void swapEmergency(Emergency *a, Emergency *b) {

    Emergency temp = *a;
    *a = *b;
    *b = temp;
}

static void heapifyUp(int index) {

    while (index > 0) {

        int parent = (index - 1) / 2;

        if (emergencyHeap[parent].severity >=
            emergencyHeap[index].severity) {
            break;
        }

        swapEmergency(
            &emergencyHeap[parent],
            &emergencyHeap[index]
        );

        index = parent;
    }
}

static void heapifyDown(int index) {

    while (1) {

        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < emergencyCount &&
            emergencyHeap[left].severity >
            emergencyHeap[largest].severity) {

            largest = left;
        }

        if (right < emergencyCount &&
            emergencyHeap[right].severity >
            emergencyHeap[largest].severity) {

            largest = right;
        }

        if (largest == index) {
            break;
        }

        swapEmergency(
            &emergencyHeap[index],
            &emergencyHeap[largest]
        );

        index = largest;
    }
}

int addEmergency(int id, int severity) {

    Patient *p = searchBST(root, id);

    if (p == NULL ||
        emergencyCount >= MAX_EMERGENCY ||
        severity < 1 ||
        severity > 5) {

        return 0;
    }

    for (int i = 0; i < emergencyCount; i++) {

        if (emergencyHeap[i].id == id) {
            return 0;
        }
    }

    Emergency e;

    e.id = id;
    e.severity = severity;

    copyText(e.name, sizeof(e.name), p->name);
    copyText(e.problem, sizeof(e.problem), p->problem);

    emergencyHeap[emergencyCount] = e;

    heapifyUp(emergencyCount);

    emergencyCount++;

    return 1;
}

int getEmergencyCount(void) {
    return emergencyCount;
}

int getEmergencyId(int index) {

    if (index < 0 || index >= emergencyCount) {
        return -1;
    }

    return emergencyHeap[index].id;
}

int getEmergencySeverity(int index) {

    if (index < 0 || index >= emergencyCount) {
        return -1;
    }

    return emergencyHeap[index].severity;
}

const char *getEmergencyText(int index, int field) {

    if (index < 0 || index >= emergencyCount) {
        return "";
    }

    return field == 0
        ? emergencyHeap[index].name
        : field == 1
        ? emergencyHeap[index].problem
        : "";
}

int treatNextEmergency(void) {

    if (emergencyCount == 0) {
        return -1;
    }

    int treatedID = emergencyHeap[0].id;

    emergencyHeap[0] = emergencyHeap[--emergencyCount];

    if (emergencyCount > 0) {
        heapifyDown(0);
    }

    return treatedID;
}

/* =========================================
   4. CIRCULAR QUEUE
   APPOINTMENT MANAGEMENT
   ========================================= */

int getAppointmentCount(void) {
    return appointmentCount;
}

int bookAppointment(int id) {

    Patient *p = searchBST(root, id);

    if (p == NULL ||
        appointmentCount >= MAX_APPOINTMENTS) {
        return 0;
    }

    for (int i = 0; i < appointmentCount; i++) {

        int index = (front + i) % MAX_APPOINTMENTS;

        if (appointmentQueue[index].id == id) {
            return 0;
        }
    }

    rear = (rear + 1) % MAX_APPOINTMENTS;

    appointmentQueue[rear].id = id;

    copyText(
        appointmentQueue[rear].name,
        sizeof(appointmentQueue[rear].name),
        p->name
    );

    appointmentCount++;

    return 1;
}

int getAppointmentId(int index) {

    if (index < 0 || index >= appointmentCount) {
        return -1;
    }

    int position = (front + index) % MAX_APPOINTMENTS;

    return appointmentQueue[position].id;
}

const char *getAppointmentName(int index) {

    if (index < 0 || index >= appointmentCount) {
        return "";
    }

    int position = (front + index) % MAX_APPOINTMENTS;

    return appointmentQueue[position].name;
}

int serveNextAppointment(void) {

    if (appointmentCount == 0) {
        return -1;
    }

    int servedID = appointmentQueue[front].id;

    front = (front + 1) % MAX_APPOINTMENTS;

    appointmentCount--;

    if (appointmentCount == 0) {
        front = 0;
        rear = -1;
    }

    return servedID;
}

/* =========================================
   5. BUBBLE SORT
   PATIENT SORTING
   ========================================= */

static void swapPatient(Patient **a, Patient **b) {

    Patient *temp = *a;
    *a = *b;
    *b = temp;
}

static void bubbleSortPatients(Patient *arr[], int count) {

    for (int i = 0; i < count - 1; i++) {

        int swapped = 0;

        for (int j = 0; j < count - i - 1; j++) {

            if (arr[j]->id > arr[j + 1]->id) {

                swapPatient(&arr[j], &arr[j + 1]);

                swapped = 1;
            }
        }

        if (!swapped) {
            break;
        }
    }
}

static void prepareSortedPatients(void) {

    for (int i = 0; i < totalPatients; i++) {
        sortedPatients[i] = patientPool[i];
    }

    bubbleSortPatients(sortedPatients, totalPatients);
}

int getSortedPatientId(int index) {

    if (index < 0 || index >= totalPatients) {
        return -1;
    }

    prepareSortedPatients();

    return sortedPatients[index]->id;
}

int getSortedPatientAge(int index) {

    if (index < 0 || index >= totalPatients) {
        return -1;
    }

    prepareSortedPatients();

    return sortedPatients[index]->age;
}

const char *getSortedPatientText(int index, int field) {

    if (index < 0 || index >= totalPatients) {
        return "";
    }

    prepareSortedPatients();

    return patientField(sortedPatients[index], field);
}

/* =========================================
   INITIALIZE SAMPLE PATIENTS
   ========================================= */

void initializeSystem(void) {

    if (totalPatients > 0) {
        return;
    }

    insertPatient(createPatient(
        101, 25, "Rahul Sharma", "Male",
        "2001-04-12", "9876543210",
        "rahul.sharma@gmail.com", "B+",
        "9876501234", "General Medicine",
        "Dr. Anil Kumar", "Jayanagar, Bengaluru",
        "Fever and body pain",
        "No known chronic conditions",
        "None", "Routine health checkup in 2024"
    ));

    insertPatient(createPatient(
        102, 32, "Priya Nair", "Female",
        "1994-08-21", "9876543211",
        "priya.nair@gmail.com", "O+",
        "9876501235", "Neurology",
        "Dr. Meera Rao", "Indiranagar, Bengaluru",
        "Severe headache", "Migraine",
        "Dust allergy", "Previous migraine consultation"
    ));

    insertPatient(createPatient(
        103, 45, "Arun Kumar", "Male",
        "1981-02-10", "9876543212",
        "arun.kumar@gmail.com", "A+",
        "9876501236", "Cardiology",
        "Dr. Anil Kumar", "Mysuru, Karnataka",
        "Heart pain", "Hypertension",
        "Penicillin", "Cardiac evaluation in 2023"
    ));

    insertPatient(createPatient(
        104, 28, "Sneha Reddy", "Female",
        "1998-11-05", "9876543213",
        "sneha.reddy@gmail.com", "AB+",
        "9876501237", "General Medicine",
        "Dr. Kavya Rao", "Whitefield, Bengaluru",
        "Cold and cough", "Asthma",
        "Pollen", "Asthma follow-up in 2025"
    ));

    insertPatient(createPatient(
        105, 52, "Kiran Patel", "Male",
        "1974-01-18", "9876543214",
        "kiran.patel@gmail.com", "B-",
        "9876501238", "General Medicine",
        "Dr. Rajesh Shah", "Rajajinagar, Bengaluru",
        "Diabetes", "Type 2 Diabetes",
        "None", "Diabetes monitoring since 2020"
    ));

    insertPatient(createPatient(
        106, 60, "Meena Joseph", "Female",
        "1966-03-29", "9876543215",
        "meena.joseph@gmail.com", "O-",
        "9876501239", "Emergency",
        "Dr. Meera Rao", "Koramangala, Bengaluru",
        "Breathing difficulty", "Hypertension",
        "Sulfa drugs", "Respiratory review in 2024"
    ));

    insertPatient(createPatient(
        107, 35, "Ravi Shetty", "Male",
        "1991-07-14", "9876543216",
        "ravi.shetty@gmail.com", "A-",
        "9876501240", "Orthopaedics",
        "Dr. Vivek Rao", "Hubballi, Karnataka",
        "Leg injury", "No known conditions",
        "Latex", "Previous ankle sprain in 2022"
    ));

    insertPatient(createPatient(
        108, 22, "Anjali Verma", "Female",
        "2004-09-02", "9876543217",
        "anjali.verma@gmail.com", "AB-",
        "9876501241", "General Medicine",
        "Dr. Kavya Rao", "Electronic City, Bengaluru",
        "Stomach pain", "Gastritis",
        "None", "No major previous illness"
    ));

    insertPatient(createPatient(
        109, 48, "Suresh Gowda", "Male",
        "1978-12-16", "9876543218",
        "suresh.gowda@gmail.com", "O+",
        "9876501242", "Cardiology",
        "Dr. Anil Kumar", "Mandya, Karnataka",
        "Chest pain", "High cholesterol",
        "Iodine contrast", "Cardiac consultation in 2022"
    ));

    insertPatient(createPatient(
        110, 30, "Divya Menon", "Female",
        "1996-05-24", "9876543219",
        "divya.menon@gmail.com", "A+",
        "9876501243", "Neurology",
        "Dr. Meera Rao", "Malleshwaram, Bengaluru",
        "Migraine", "Migraine",
        "None", "Neurology consultation in 2025"
    ));

    rebuildBST();

    /* Sample emergency patients */

    addEmergency(103, 5);
    addEmergency(109, 4);
    addEmergency(106, 3);
}