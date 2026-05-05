#include <iostream>
#include <vector>
#include<unordered_map>
#include <string>
#include <functional>
#include <windows.h>
#include <algorithm>
#include <queue>
#include <fstream>

using namespace std;

// Color codes
#define RESET_COLOR 7
#define RED_COLOR 4
#define GREEN_COLOR 2
#define YELLOW_COLOR 6
#define BLUE_COLOR 1
#define MAGENTA_COLOR 5
#define CYAN_COLOR 3
#define BOLDWHITE_COLOR 15

enum class Role { Admin, Doctor, Patient };

struct User {
    string username;
    string passwordHash;
    Role role;
};
struct Doctor {
    string id;
    string name;
    string specialization;
    int experience; // in years
    double salary;  // monthly salary
    int workHoursPerWeek; // hours worked per week
};
//6666666666666666666666666666666666666666666666666666666666666666666666666666666666
struct Prescription {
    string medicine;
    string dosage;
    string instructions;
};
struct Appointment {
    string doctorName;
    string date;    // Format: YYYY-MM-DD
    string time;    // Format: HH:MM
    string reason;
};
//55555555555555555555555555555555555555555555555555555555555555555555555555555555555555
struct Patient {
    string id;
   string name;
    int age;
    int passward;
    string disease;
    string gender;
    string email;
    int phone;
    Patient *next;
    Patient *prev;
 vector<Prescription> prescriptions;
vector<Appointment> appointments;
    bool operator<(const Patient& other) const {
        return name < other.name;
    }
};

struct Patient *start = NULL;
#define MAX_SIZE 50
string MyQueue[MAX_SIZE];
 int fron=-1,rear=-1;
 // Global pointer to the head of the patient linked list
Patient* patientHead = nullptr;
unordered_map<string, Patient> hospitalDB;
unordered_map<string, Doctor> doctorDB;
queue<string> appointmentQueue; // Stores patient names or IDs
queue<Patient*> waitingQueue;
string loggedInPatientId; // Global variable (only for patients)
vector<User> users;
User* currentUser = nullptr;

string hashPassword(const string& password) {
    return to_string(hash<string>{}(password));
}

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void displayTitle(const string& title) {
    setColor(BOLDWHITE_COLOR);
    cout << "\n====================\n" << title << "\n====================\n";
    setColor(RESET_COLOR);
}

void displayWelcomeMessage() {
    setColor(BOLDWHITE_COLOR);
    cout << "\n====================\n";
    setColor(MAGENTA_COLOR);
    cout << " Welcome to TibebeGion Hospital Management Portal! 🏥\n";
    setColor(CYAN_COLOR);
    cout << " Your one-stop solution for hospital management.\n";
    cout << "====================\n" << RESET_COLOR;
}

void addUser(const string& username, const string& password, Role role) {
    users.push_back({username, hashPassword(password), role});
}

bool authenticate(const string& username, const string& password) {
    string passwordHash = hashPassword(password);
    for (auto& user : users) {
        if (user.username == username && user.passwordHash == passwordHash) {
            currentUser = &user;
            return true;
        }
    }
    return false;
}
bool compareById(Patient* a, Patient* b) {
    return a->id < b->id;
}
//9999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999
void exportPatientsToCSV(Patient* head) {
    ofstream file("patients.csv");
    file << "ID,Name,Age,Gender,Disease,Phone\n";

    Patient* current = head;
    while (current != nullptr) {
        file << current->id << "," << current->name << "," << current->age << ","
             << current->gender << "," << current->disease << "," << current->phone << "\n";
        current = current->next;
    }

    file.close();
    setColor(GREEN_COLOR);
    cout << "📁 Patient data exported to patients.csv\n";
    cout << "====================\n" << RESET_COLOR;
}

void addMultiplePatientsAtStart() {
    int num;
    cout << "Enter number of patients to add at the start: ";
    cin >> num;

    for (int i = 0; i < num; ++i) {
        Patient* temp = new Patient;
     // Collect patient detail
        cout << "\nEnter ID (used as username): ";
        cin >> temp->id;
        cout << "Enter Name: ";
        cin >> temp->name;
       cout << "Enter Age: ";
        cin >> temp->age;
        cout<<"Enter Patient phone number";
        cin>>temp->phone;
        cout << "Enter Disease: ";
        cin >> temp->disease;
        string password;
        cout << "Set Password for Patient: ";
        cin >> password;
        // Linked list pointer setup
        temp->next = start;
        temp->prev = nullptr;

        if (start != nullptr)
            start->prev = temp;
         start = temp;
         // Create login for the patient
        addUser(temp->id, password, Role::Patient);
          waitingQueue.push(temp);  // Add patient to waiting queue
        // Success message
         setColor(GREEN_COLOR);
        cout << "✔️ Patient and User account added!\n";
        cout << "====================\n" << RESET_COLOR;
    }
 exportPatientsToCSV(start);
}

void aEnd() {
    int num;
    cout << "Enter number of patients to add at the end: ";
    cin >> num;

    for (int i = 0; i < num; ++i) {
        Patient* temp = new Patient;

        // Collect patient details
        cout << "\nEnter ID (used as username): ";
        cin >> temp->id;
        cout << "Enter Name: ";
        cin >> temp->name;
        cout << "Enter Age: ";
        cin >> temp->age;
         cout<<"Enter Patient phone number";
        cin>>temp->phone;
        cout << "Enter Disease: ";
        cin >> temp->disease;

        string password;
        cout << "Set Password for Patient: ";
        cin >> password;

        temp->next = nullptr;
        temp->prev = nullptr;

        // Add to end of list
        if (start == nullptr) {
            start = temp;
        } else {
            Patient* temp1 = start;
            while (temp1->next != nullptr)
                temp1 = temp1->next;

            temp1->next = temp;
            temp->prev = temp1;
        }

        // Create user account
        addUser(temp->id, password, Role::Patient);
          waitingQueue.push(temp);  // Add patient to waiting queue
// Feedback message
        setColor(GREEN_COLOR);
        cout << "✔️ Patient and User account added!\n";
        cout << "====================\n" << RESET_COLOR;
    }
     exportPatientsToCSV(start);//Saves the added patient on the same folder wiht this project saved
}

void aMiddle() {
    if (start == NULL) {
        addMultiplePatientsAtStart(); // If list is empty, add at start
    } else if (start->next == NULL) {
        aEnd(); // If only one element, add at end
    } else {
        string nameToFind;
        Patient* temp = new Patient;
        Patient* temp1;

        // Collect new patient details
        cout << "\nEnter ID (used as username): ";
        cin >> temp->id;
        cout << "Enter Name: ";
        cin >> temp->name;
        cout << "Enter Age: ";
        cin >> temp->age;
        cout << "Enter Phone Number: ";
        cin >> temp->phone;
        cout << "Enter Disease: ";
        cin >> temp->disease;

        string password;
        cout << "Set Password for Patient: ";
        cin >> password;

        temp->next = nullptr;
        temp->prev = nullptr;

        // Ask where to insert
        cout << "Insert after patient with name: ";
        cin >> nameToFind;

        temp1 = start;
        while (temp1 != nullptr && temp1->name != nameToFind) {
            temp1 = temp1->next;
        }

        if (temp1 == nullptr) {
            setColor(RED_COLOR);
            cout << "❌ Patient name not found.\n";
            cout << "====================\n" << RESET_COLOR;
            delete temp; // Prevent memory leak
        } else {
            // Insert after temp1
            temp->next = temp1->next;
            temp->prev = temp1;

            if (temp1->next != nullptr) {
                temp1->next->prev = temp;
            }

            temp1->next = temp;

            // Register user
            addUser(temp->id, password, Role::Patient);
        waitingQueue.push(temp);  // Add patient to waiting queue
            // Success message
            setColor(GREEN_COLOR);
            cout << "✔️ Patient and User account added after " << nameToFind << ".\n";
            cout << "====================\n" << RESET_COLOR;
        }
    }
     exportPatientsToCSV(start);
}


void deleteMultiplePatientsAtStart() {
    if (start == nullptr) {
        setColor(RED_COLOR);
        cout << "❌ No patients to delete.\n";
        cout << "====================\n" << RESET_COLOR;
        return;
    }

    int count;
    cout << "Enter number of patients to delete from the start: ";
    cin >> count;

    for (int i = 0; i < count; ++i) {
        if (start == nullptr) {
            setColor(YELLOW_COLOR);
            cout << "⚠️ No more patients left to delete.\n";
            cout << "====================\n" << RESET_COLOR;
            break;
        }

        Patient* temp = start;
        start = start->next;
        if (start != nullptr)
            start->prev = nullptr;

        setColor(GREEN_COLOR);
        cout << "✔️ Deleted patient: " << temp->name << "\n";
        cout << "====================\n" << RESET_COLOR;

        delete temp;
    }
    exportPatientsToCSV(start);
}

void deleteMultiplePatientsAtEnd() {
    if (start == nullptr) {
        setColor(RED_COLOR);
        cout << "❌ No patients to delete.\n";
        cout << "====================\n" << RESET_COLOR;
        return;
    }

    int count;
    cout << "Enter number of patients to delete from the end: ";
    cin >> count;

    for (int i = 0; i < count; ++i) {
        if (start == nullptr) {
            setColor(YELLOW_COLOR);
            cout << "⚠️ No more patients left to delete.\n";
            break;
        }

        Patient* current = start;

        // Traverse to the end
        while (current->next != nullptr) {
            current = current->next;
        }

        if (current->prev != nullptr)
            current->prev->next = nullptr;
        else
            start = nullptr;  // List had only one element

        setColor(GREEN_COLOR);
        cout << "✔️ Deleted patient: " << current->name << "\n";
        delete current;
    }
     exportPatientsToCSV(start);
}


void deleteMultiplePatientsByName() {
    if (start == nullptr) {
        setColor(RED_COLOR);
        cout << "❌ No patients to delete.\n";
        return;
    }

    int count;
    cout << "Enter number of patients to delete by name: ";
    cin >> count;

    for (int i = 0; i < count; ++i) {
        string name;
        cout << "Enter name of patient to delete: ";
        cin >> name;

        Patient* current = start;
        while (current != nullptr && current->name != name) {
            current = current->next;
        }

        if (current == nullptr) {
            setColor(RED_COLOR);
            cout << "❌ Patient \"" << name << "\" not found.\n";
            continue;
        }

        if (current->prev != nullptr)
            current->prev->next = current->next;
        else
            start = current->next;

        if (current->next != nullptr)
            current->next->prev = current->prev;

        setColor(GREEN_COLOR);
        cout << "✔️ Deleted patient: " << current->name << "\n";
        delete current;
    }
     exportPatientsToCSV(start);
}

void displayAllPatients() {
    if (start == nullptr) {
        setColor(RED_COLOR);
        cout << "❌ No patients found.\n";
        cout << "====================\n" << RESET_COLOR;
        return;
    }

    Patient* current = start;
    setColor(GREEN_COLOR);
    cout << "\n📋 Patient List:\n";
    cout << "====================\n";

    while (current != nullptr) {
        cout << "ID: " << current->id << "\n";
        cout << "Name: " << current->name << "\n";
        cout << "Age: " << current->age << "\n";
        cout << "Phone: " << current->phone << "\n";
        cout << "Disease: " << current->disease << "\n";
        cout << "--------------------\n";
        current = current->next;
    }

    cout << RESET_COLOR;
     exportPatientsToCSV(start);
}
//88888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888888//99999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999999
bool Is_Full(){
 return (rear==MAX_SIZE-1);
 }
  bool IsEmpty(){
  	return (fron==-1&&rear==-1);
  }

  void Enqueue(){
  string body;
   setColor(CYAN_COLOR);
  	cout<<"Enter the value of  body\n";
  	cin>>body;
  	if (Is_Full()){
             setColor( GREEN_COLOR);
  		cout<<"The List is Full\n";
	  }
	  else{
	  	if(IsEmpty()){
	  		fron=rear=0;
	  		 MyQueue[rear]=body;
		  }
		  else{
		  	rear++;
		  	 MyQueue[rear]=body;
		  }
	  }

	  }
	   void Dequeue(){
  	string  body;
  	  setColor( RED_COLOR);
  	cout<<"Enter the value of n\n";
  	cin>>body;
  	if (IsEmpty()){
              setColor( RED_COLOR);
  		cout<<"The List is Empty\n";
	  }
	  else{
	  	if(fron==rear){
	  		fron=rear=-1;
		}
		  else{
		  	fron++;
		  }
	  }

	  }
	  void Peak(){
	  	if(IsEmpty()){
                  setColor( RED_COLOR);
	  		cout<<"The List is Empty\n";
		  }
		  else{
		  	cout<<MyQueue[fron];
		  }
	  }
	   void display(){
	  if(IsEmpty()){
              setColor( RED_COLOR);
	  		cout<<"The List is Empty\n";
	  }
	  else{
	  	for(int i=fron;i<=rear;i++){
 setColor( YELLOW_COLOR);
	  		cout<<MyQueue[i]<<",";
		  }
		  cout<<endl;
	  }}
//77777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777
void prescribeMedications() {
    string patientId;
    cout << "Enter Patient ID to prescribe medications: ";
    cin >> patientId;

    Patient* current = start;
    while (current != nullptr && current->id != patientId) {
        current = current->next;
    }

    if (current == nullptr) {
        setColor(RED_COLOR);
        cout << "❌ Patient not found.\n";
        setColor(RESET_COLOR);
        return;
    }

    int medCount;
    cout << "Enter number of medications to prescribe: ";
    cin >> medCount;
    cin.ignore(); // Important to flush newline before getline

    for (int i = 0; i < medCount; ++i) {
        Prescription p;
        cout << "\n📌 Medication " << (i + 1) << ":\n";
        cout << "Enter medicine name: ";
        getline(cin, p.medicine);
        cout << "Enter dosage: ";
        getline(cin, p.dosage);
        cout << "Enter instructions: ";
        getline(cin, p.instructions);
        current->prescriptions.push_back(p);
    }

    setColor(GREEN_COLOR);
    cout << "✔️ Medications successfully prescribed for patient: " << current->name << "\n";
    setColor(RESET_COLOR);
}

void prescribeForMultiplePatients() {
    int numPatients;
    cout << "Enter number of patients to prescribe medications for: ";
    cin >> numPatients;

    for (int i = 0; i < numPatients; ++i) {
        cout << "\n--- Prescription " << (i + 1) << " ---\n";
        prescribeMedications(); // Call single patient prescription logic
    }
}
void viewPrescriptions(const string& patientId) {
    Patient* current = start;
    while (current != nullptr && current->id != patientId) {
        current = current->next;
    }

    if (current == nullptr) {
        setColor(RED_COLOR);
        cout << "❌ Patient not found.\n";
        setColor(RESET_COLOR);
        return;
    }

    setColor(YELLOW_COLOR);
    cout << "\n📋 Prescriptions for " << current->name << ":\n";
    setColor(RESET_COLOR);

    if (current->prescriptions.empty()) {
        cout << "No medications prescribed yet.\n";
    } else {
        for (const Prescription& p : current->prescriptions) {
            cout << "- Medicine: " << p.medicine << "\n";
            cout << "  Dosage: " << p.dosage << "\n";
            cout << "  Instructions: " << p.instructions << "\n";
            cout << "-----------------------------\n";
        }
    }
}

void bookAppointment() {
    string patientId;
    cout << "Enter Patient ID to book appointment for: ";
    cin >> patientId;

    Patient* current = start;
    while (current != nullptr && current->id != patientId) {
        current = current->next;
    }

    if (current == nullptr) {
        setColor(RED_COLOR);
        cout << "❌ Patient not found.\n";
        setColor(RESET_COLOR);
        return;
    }

    Appointment appt;
    cout << "Enter Doctor's Name: ";
    cin.ignore();
    getline(cin, appt.doctorName);

    cout << "Enter Appointment Date (YYYY-MM-DD): ";
    getline(cin, appt.date);

    cout << "Enter Appointment Time (HH:MM): ";
    getline(cin, appt.time);

    cout << "Enter Reason for Appointment: ";
    getline(cin, appt.reason);

    current->appointments.push_back(appt);

    setColor(GREEN_COLOR);
    cout << "✔️ Appointment successfully booked for patient " << current->name << ".\n";
    setColor(RESET_COLOR);
}
void viewAppointments(const string& patientId) {
    Patient* current = start;
    while (current != nullptr && current->id != patientId) {
        current = current->next;
    }

    if (current == nullptr) {
        setColor(RED_COLOR);
        cout << "❌ Patient not found.\n";
        setColor(RESET_COLOR);
        return;
    }

    if (current->appointments.empty()) {
        setColor(YELLOW_COLOR);
        cout << "⚠️ No appointments booked yet for " << current->name << ".\n";
        setColor(RESET_COLOR);
        return;
    }

    setColor(BLUE_COLOR);
    cout << "\n📅 Appointments for " << current->name << ":\n";
    setColor(RESET_COLOR);
    for (const auto& appt : current->appointments) {
        cout << "- Doctor: " << appt.doctorName << ", Date: " << appt.date
             << ", Time: " << appt.time << ", Reason: " << appt.reason << "\n";
    }
}

void callNextPatient() {
    if (waitingQueue.empty()) {
        setColor(YELLOW_COLOR);
        cout << "📢 No patients in the waiting queue.\n";
        setColor(RESET_COLOR);
        return;
    }

    Patient* next = waitingQueue.front();
    waitingQueue.pop();

    setColor(BLUE_COLOR);
    cout << "📢 Now Calling: " << next->name << " (ID: " << next->id << ")\n";
    setColor(RESET_COLOR);
}
void displayQueue() {
    if (waitingQueue.empty()) {
        setColor(YELLOW_COLOR);
        cout << "\n📋 Waiting list is empty.\n";
        setColor(RESET_COLOR);
        return;
    }

    setColor(CYAN_COLOR);
    cout << "\n📋 Current Waiting List:\n";
    setColor(RESET_COLOR);

    queue<Patient*> tempQueue = waitingQueue; // Make a copy to preserve original queue
    int position = 1;
    while (!tempQueue.empty()) {
        Patient* p = tempQueue.front();
        cout << position++ << ". " << p->name << " (ID: " << p->id << ")\n";
        tempQueue.pop();
    }
}
//77777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777777
void addDoctor() {
    int num;
    cout << "Enter number of doctors to add: ";
    cin >> num;
    for (int i = 0; i < num; ++i) {
        string u, p;
        cout << "Username: "; cin >> u;
        cout << "Password: "; cin >> p;
        addUser(u, p, Role::Doctor);
        setColor(GREEN_COLOR); cout << "✔️ Doctor added\n"; setColor(RESET_COLOR);
    }
}

void deleteDoctor() {
    int num;
    cout << "Enter number of doctors to delete: ";
    cin >> num;
    for (int i = 0; i < num; ++i) {
        string u;
        cout << "Username to delete: "; cin >> u;
        auto it = remove_if(users.begin(), users.end(), [&](User& usr) {
            return usr.username == u && usr.role == Role::Doctor;
        });
        if (it != users.end()) {
            users.erase(it, users.end());
            setColor(GREEN_COLOR); cout << "✔️ Deleted\n";
        } else {
            setColor(RED_COLOR); cout << "✖️ Not found\n";
        }
    }
    setColor(RESET_COLOR);
}

void viewAllDoctors() {
    displayTitle("📜 All Doctors");
    setColor(CYAN_COLOR);
    for (auto& u : users)
        if (u.role == Role::Doctor)
            cout << "Username: " << u.username << "\n";
    setColor(RESET_COLOR);
}

Patient* binarySearchById(vector<Patient*>& patients, const string& targetId) {
    int low = 0, high = patients.size() - 1;

    while (low <= high) {
        int mid = (low + high) / 2;
        if (patients[mid]->id == targetId) {
            return patients[mid]; // Found
        } else if (patients[mid]->id < targetId) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return nullptr; // Not found
}
void searchPatientByIdBinary(Patient* start) {
    vector<Patient*> patientList;

    // Copy linked list to vector
    Patient* current = start;
    while (current != nullptr) {
        patientList.push_back(current);
        current = current->next;
    }// Sort by ID
sort(patientList.begin(), patientList.end(), compareById);

    string targetId;
    cout << "Enter Patient ID to search: ";
    cin >> targetId;

    Patient* found = binarySearchById(patientList, targetId);
    if (found != nullptr) {
        setColor(GREEN_COLOR);
        cout << "✔️ Patient Found:\n";
        cout << "ID: " << found->id << "\n";
        cout << "Name: " << found->name << "\n";
        cout << "Age: " << found->age << "\n";
        cout << "Disease: " << found->disease << "\n";
        cout << "Phone: " << found->phone << "\n";
    } else {
        setColor(RED_COLOR);
        cout << "❌ Patient not found.\n";
    }

    setColor(RESET_COLOR);
}

void insertionSortByName() {
    if (start == nullptr || start->next == nullptr) {
        return; // Already sorted or empty
    }

    Patient* sorted = nullptr; // Start of sorted list
    Patient* current = start;

    while (current != nullptr) {
        Patient* next = current->next; // Save next node
        current->prev = current->next = nullptr;

        // Insert current into sorted list
        if (sorted == nullptr || current->name < sorted->name) {
            // Insert at beginning
            current->next = sorted;
            if (sorted != nullptr)
                sorted->prev = current;
            sorted = current;
        } else {
            // Insert in the middle or end
            Patient* temp = sorted;
            while (temp->next != nullptr && temp->next->name < current->name) {
                temp = temp->next;
            }

            current->next = temp->next;
            if (temp->next != nullptr)
                temp->next->prev = current;

            temp->next = current;
            current->prev = temp;
        }

        current = next;
    }

    start = sorted;

    setColor(GREEN_COLOR);
    cout << "✔️ Patients sorted by name using Insertion Sort!\n";
    setColor(RESET_COLOR);
}

void viewMyData() {
    for (auto& p : hospitalDB)
        if (p.second.id == currentUser->username) { // assuming Patient ID = username
            cout << "ID: " << p.second.id << ", Name: " << p.second.name << ", Age: " << p.second.age << ", Disease: " << p.second.disease << "\n";
            return;
        }
    setColor(RED_COLOR); cout << "✖️ No data found\n"; setColor(RESET_COLOR);
}
void viewPatientOwnInfo(const string& loggedInId) {
    Patient* current = start;
    while (current != nullptr) {
        if (current->id == loggedInId) {
            setColor(BLUE_COLOR);
            cout << "\n👤 Patient Profile:\n";
            cout << "ID: " << current->id << "\n";
            cout << "Name: " << current->name << "\n";
            cout << "Age: " << current->age << "\n";
            cout << "Disease: " << current->disease << "\n";
            cout << "Phone: " << current->phone << "\n";
            setColor(RESET_COLOR);

            cout << "\n💊 Prescriptions:\n";
            if (current->prescriptions.empty()) {
                cout << "No prescriptions yet.\n";
            } else {
                for (const auto& p : current->prescriptions) {
                    cout << "- Medicine: " << p.medicine
                         << ", Dosage: " << p.dosage
                         << ", Instructions: " << p.instructions << "\n";
                }
            }

            cout << "\n📅 Appointments:\n";
            if (current->appointments.empty()) {
                cout << "No appointments yet.\n";
            } else {
                for (const auto& a : current->appointments) {
                    cout << "- Date: " << a.date
                         << ", Time: " << a.time
                         << ", Doctor: " << a.doctorName << "\n";
                }
            }

            return;
        }
        current = current->next;
    }

    setColor(RED_COLOR);
    cout << "❗ Patient not found.\n";
    setColor(RESET_COLOR);
}

void displaySearchAndSortMenu() {
    int choice;
    do {
        // 🔵 Set color to blue for the whole menu section
        setColor( CYAN_COLOR);
        cout << "\n🔍 Search & Sort Menu\n";
        cout << "====================\n";
        cout << "1. Binary Search by Patient ID\n";
        cout << "2. Insertion Sort by Patient Name\n";
        cout << "3. Display the Sorted List\n";
        cout << "4. Back to Main Menu\n";
        setColor(RESET_COLOR); // Reset to normal after the menu

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                searchPatientByIdBinary(start);
                break;
                case 2:
                insertionSortByName();
                setColor(YELLOW_COLOR);
                cout << "✔️ Patients sorted successfully by name!\n";
                setColor(RESET_COLOR);
                break;
                case 3:
                displayAllPatients();
                break;
                case 4:
                setColor(YELLOW_COLOR);
                cout << "🔙 Returning to Main Menu...\n";
                setColor(RESET_COLOR);
                break;
               default:
                setColor(RED_COLOR);
                cout << "❗ Invalid choice. Try again.\n";
                setColor(RESET_COLOR);
        }
    } while (choice != 4);
}
void ListDeveloper(){
    setColor( BOLDWHITE_COLOR);
    cout<<"🖐🖐🖐Wellcome To Section B Group 9 Developer Lists"<<endl;
cout<<"list Of developers\n";
setColor(RESET_COLOR);
setColor(CYAN_COLOR);
cout<<"1."<<"Name:Chalachew Akilew"<<"----------------------------------------------"<<"ID:BDU1601197"<<endl;
setColor(RESET_COLOR);
return;
}


//3333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333
void DoublelinkedList(){
int  choice;
do {
        displayTitle("Options to add the Patient in the form LInked lList  ");
setColor( YELLOW_COLOR);
        cout << "1.Add Patient at the first "<<endl;
        cout << "2.Add Patient at the end "<<endl;
        cout << "3. Add Patient at the Middle"<<endl;
        cout << "4. delete the Patient at the first"<<endl;
        cout << "5. delete the Patient at the end"<<endl;
        cout<<"6.Delete the  Patient at the Middle"<<endl;
        cout<<"7.:displayAllPatients"<<endl;
        cout << "8. Back\n";
        cout << "Choice: ";
        cin >> choice;
         cout << "====================\n" << RESET_COLOR;
        switch (choice) {
            case 1: addMultiplePatientsAtStart(); break;
            case 2: aEnd(); break;
            case 3:aMiddle() ; break;
            case 4:deleteMultiplePatientsAtStart(); break;
            case 5:deleteMultiplePatientsAtEnd(); break;
            case 6:  deleteMultiplePatientsByName(); break;
           case 7:displayAllPatients() ;break;
            case 8: return ;
            default:
                setColor(RED_COLOR); cout << "Invalid!\n"; setColor(RESET_COLOR);
        }
    } while (true);
}
//4444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444
void enquedeque()
{
       int n;
	  	do{
	  		int c;
	  		 setColor( CYAN_COLOR);
	  		cout<<"options"<<endl;
	  		cout<<"Press 1 To Enqueue\n";
	  		cout<<"Press 2 To Dequeue\n";
	  		cout<<"Press 3 To peak\n";
	  		cout<<"Press 4 To Display\n";
	  		cin>>c;
	  		switch(c){
	  			case 1:
	  			    Enqueue();
				  display();
				   break;
	  			case 2: Dequeue();
	  			  display();
	  			   break;
	  			case 3:
	  			    Peak();
	  			  display();
	  			  break;
	  		    case 4:
	  		        display();
	  		    break;
	  		    default:
	  		    	cout<<"pless Enter the valid options "<<endl;
			  }
			   setColor( BLUE_COLOR);
			   cout<<"Do You Want To Countnue Press 1 for yes or 0 for No"<<endl;
		  cin>>n;
		  }
		  while(n!=0);
	  }
//1111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111
void displayMainMenu() {
    int choice;
    do {
        setColor(BLUE_COLOR);
        displayTitle("🏥 Main Menu");
        setColor(RESET_COLOR);

        if (currentUser->role == Role::Admin) {
            cout << "1. Add and Delete Patients\n"
                 << "2. Add Doctors\n"
                 << "3. Delete Doctors\n"
                 << "4. View Doctors\n"
                 << "5. Algorithm Menu\n"
                 << "6. Export Patients to CSV\n"
                 << "7. Enqueue and Dequeue\n"
                 <<"8.List Of Developers\n"
                 << "9. Logout\n"
                 << "Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: DoublelinkedList(); break;
                case 2: addDoctor(); break;
                case 3: deleteDoctor(); break;
                case 4: viewAllDoctors(); break;
                case 5: displaySearchAndSortMenu(); break;
                case 6: exportPatientsToCSV(start); break;
                case 7: enquedeque(); break;
                case 8:  ListDeveloper();break;
                case 9:return ;
                default:
                    setColor(RED_COLOR); cout << "Invalid!\n"; setColor(RESET_COLOR);
            }

        } else if (currentUser->role == Role::Doctor) {
            cout << "1. View My Data\n"
                 << "2. Prescribe Medications\n"
                 << "3. Book Appointment\n"
                 << "4. View Prescriptions\n"
                 << "5. View Appointments\n"
                 << "6. Call Next Patient\n"
                 << "7. Display Queue\n"
                 << "8. Logout\n"
                 << "Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: viewMyData(); break;
                case 2: prescribeForMultiplePatients(); break;
                case 3: bookAppointment(); break;
                case 4: {
                    string id; cout << "Enter Patient ID: "; cin >> id;
                    viewPrescriptions(id); break;
                }
                case 5: {
                    string id; cout << "Enter Patient ID: "; cin >> id;
                    viewAppointments(id); break;
                }
                case 6: callNextPatient(); break;
                case 7: displayQueue(); break;
                case 8: return;
                default:
                    setColor(RED_COLOR); cout << "Invalid!\n"; setColor(RESET_COLOR);
            }

        } else if (currentUser->role == Role::Patient) {
            // 🆕 New Patient Menu
            cout << "1. View My Information\n"
                 << "2. View My Prescriptions\n"
                 << "3. View My Appointments\n"
                 << "4. Logout\n"
                 << "Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: viewMyData(); break;//no any data to put it we must define function
                case 2: viewPrescriptions(currentUser->username); break;
                case 3: viewAppointments(currentUser->username); break;
                case 4: return;
                default:
                    setColor(RED_COLOR); cout << "Invalid!\n"; setColor(RESET_COLOR);
            }
        }

    } while (true);
}


int main() {
    displayWelcomeMessage();
    // Preload some users
    addUser("admin", "admin123", Role::Admin);
    addUser("doc1", "doc123", Role::Doctor);
    addUser("pat1", "1234", Role::Patient);

    while (true) {
        string username, password;
        displayTitle("🔐 Login");
        cout << "Username: "; cin >> username;
        cout << "Password: "; cin >> password;

        if (authenticate(username, password)) {
            setColor(GREEN_COLOR);
            cout << "✔️ Login successful!\n";
            setColor(RESET_COLOR);
            displayMainMenu();
        } else {
            setColor(RED_COLOR);
            cout << "✖️ Login failed. Try again.\n";
            setColor(RESET_COLOR);
        }
    }
return 0;
}
