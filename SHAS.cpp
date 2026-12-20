#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

// ============================================================
// SMART HEALTH APPOINTMENT SYSTEM
// Single-file OOP project | C++11
//
// Team roles:
// 1. Syed Haider Ali - Patient Module
// 2. Lakshya Pandey - Doctor Module
// 3. Paras Bora - Appointment Module
// 4. Vandana Papnoi - Admin and System Integration
//
// Data is saved in patients.txt, doctors.txt and appointments.txt.
// Keep these files in the same folder as the program.
// ============================================================


// ============================================================
// COMMON USER CLASS
// Parent class shared by Patient and Doctor.
//
// OOP concepts:
// - Encapsulation: common user data is protected.
// - Abstraction: displayDetails() is a pure virtual function.
// ============================================================

class User {
protected:
    string id;
    string name;
    string username;
    string password;

public:
    User() {}

    User(string userId, string userName, string userUsername, string userPassword) {
        id = userId;
        name = userName;
        username = userUsername;
        password = userPassword;
    }

    string getId() const { return id; }
    string getName() const { return name; }
    string getUsername() const { return username; }
    string getPassword() const { return password; }

    // Returns true only when both username and password match.
    bool checkLogin(const string& enteredUsername, const string& enteredPassword) const {
        return username == enteredUsername && password == enteredPassword;
    }

    // Each child class displays its own details.
    virtual void displayDetails() const = 0;

    virtual ~User() {}
};


// ============================================================
// ROLE 1: PATIENT MODULE
// Responsible for patient registration, login and profile data.
// Team member: Syed Haider Ali
// ============================================================

class Patient : public User {
private:
    string age;
    string phone;

public:
    Patient() {}

    Patient(string patientId, string patientName, string patientAge,
            string patientPhone, string patientUsername, string patientPassword)
        : User(patientId, patientName, patientUsername, patientPassword) {
        age = patientAge;
        phone = patientPhone;
    }

    string getAge() const { return age; }
    string getPhone() const { return phone; }

    void displayDetails() const {
        cout << left << setw(12) << id
             << setw(22) << name
             << setw(8) << age
             << setw(16) << phone << endl;
    }
};


// ============================================================
// ROLE 2: DOCTOR MODULE
// Responsible for doctor profile and doctor login.
// Team member: Lakshya Pandey
// ============================================================

class Doctor : public User {
private:
    string specialization;

public:
    Doctor() {}

    Doctor(string doctorId, string doctorName, string doctorSpecialization,
           string doctorUsername, string doctorPassword)
        : User(doctorId, doctorName, doctorUsername, doctorPassword) {
        specialization = doctorSpecialization;
    }

    string getSpecialization() const { return specialization; }

    void displayDetails() const {
        cout << left << setw(12) << id
             << setw(22) << name
             << setw(22) << specialization << endl;
    }
};


// ============================================================
// ROLE 3: APPOINTMENT MODULE
// Stores booking details and booking status.
// Team member: Paras Bora
// ============================================================

class Appointment {
private:
    string id;
    string patientId;
    string doctorId;
    string date;
    string time;
    string status;

public:
    Appointment() {}

    Appointment(string appointmentId, string pId, string dId,
                string appointmentDate, string appointmentTime,
                string appointmentStatus = "Booked") {
        id = appointmentId;
        patientId = pId;
        doctorId = dId;
        date = appointmentDate;
        time = appointmentTime;
        status = appointmentStatus;
    }

    string getId() const { return id; }
    string getPatientId() const { return patientId; }
    string getDoctorId() const { return doctorId; }
    string getDate() const { return date; }
    string getTime() const { return time; }
    string getStatus() const { return status; }

    bool isBooked() const {
        return status == "Booked";
    }

    // Cancellation changes the status; it does not erase the record.
    void cancel() {
        status = "Cancelled";
    }

    void displayDetails() const {
        cout << left << setw(12) << id
             << setw(14) << patientId
             << setw(14) << doctorId
             << setw(16) << date
             << setw(14) << time
             << status << endl;
    }
};


// ============================================================
// GLOBAL DATA AND FIXED TIME SLOTS
// Vectors hold records while the application is running.
// Text files provide permanent storage between program runs.
// ============================================================

vector<Patient> patients;
vector<Doctor> doctors;
vector<Appointment> appointments;

const string timeSlots[4] = {
    "10:00 AM", "11:00 AM", "02:00 PM", "03:00 PM"
};


// ============================================================
// COMMON INPUT AND UTILITY FUNCTIONS
// ============================================================

// Reads a full line, so names can contain spaces.
string getInput(const string& message) {
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

// Reads a menu choice and rejects non-numeric or out-of-range input.
int getChoice(const string& message, int minimum, int maximum) {
    while (true) {
        string line;
        cout << message;
        getline(cin, line);

        stringstream inputStream(line);
        int choice;
        char extraCharacter;

        if ((inputStream >> choice) &&
            !(inputStream >> extraCharacter) &&
            choice >= minimum && choice <= maximum) {
            return choice;
        }

        cout << "Invalid input. Enter a number from "
             << minimum << " to " << maximum << ".\n";
    }
}

// Prevents the file separator from breaking a saved record.
bool containsSeparator(const string& value) {
    return value.find('|') != string::npos;
}

// Creates IDs such as P001, D001 and A001.
string generateId(char prefix, int number) {
    stringstream result;
    result << prefix << setw(3) << setfill('0') << number;
    return result.str();
}

// Demonstrates runtime polymorphism through a base-class reference.
void displayUser(const User& user) {
    user.displayDetails();
}


// ============================================================
// FILE HANDLING
// Each record is stored on one line.
// The | character separates the fields.
// ============================================================

void savePatients() {
    ofstream file("patients.txt");

    if (!file) {
        cout << "Error: Could not save patients.txt\n";
        return;
    }

    for (size_t i = 0; i < patients.size(); i++) {
        file << patients[i].getId() << "|"
             << patients[i].getName() << "|"
             << patients[i].getAge() << "|"
             << patients[i].getPhone() << "|"
             << patients[i].getUsername() << "|"
             << patients[i].getPassword() << "\n";
    }
}

void saveDoctors() {
    ofstream file("doctors.txt");

    if (!file) {
        cout << "Error: Could not save doctors.txt\n";
        return;
    }

    for (size_t i = 0; i < doctors.size(); i++) {
        file << doctors[i].getId() << "|"
             << doctors[i].getName() << "|"
             << doctors[i].getSpecialization() << "|"
             << doctors[i].getUsername() << "|"
             << doctors[i].getPassword() << "\n";
    }
}

void saveAppointments() {
    ofstream file("appointments.txt");

    if (!file) {
        cout << "Error: Could not save appointments.txt\n";
        return;
    }

    for (size_t i = 0; i < appointments.size(); i++) {
        file << appointments[i].getId() << "|"
             << appointments[i].getPatientId() << "|"
             << appointments[i].getDoctorId() << "|"
             << appointments[i].getDate() << "|"
             << appointments[i].getTime() << "|"
             << appointments[i].getStatus() << "\n";
    }
}

// Reads saved data when the program starts.
void loadData() {
    string line;

    // Load patients.
    ifstream patientFile("patients.txt");
    while (getline(patientFile, line)) {
        string id, name, age, phone, username, password;
        stringstream record(line);

        if (getline(record, id, '|') &&
            getline(record, name, '|') &&
            getline(record, age, '|') &&
            getline(record, phone, '|') &&
            getline(record, username, '|') &&
            getline(record, password)) {
            patients.push_back(Patient(id, name, age, phone, username, password));
        }
    }
    patientFile.close();

    // Load doctors.
    ifstream doctorFile("doctors.txt");
    while (getline(doctorFile, line)) {
        string id, name, specialization, username, password;
        stringstream record(line);

        if (getline(record, id, '|') &&
            getline(record, name, '|') &&
            getline(record, specialization, '|') &&
            getline(record, username, '|') &&
            getline(record, password)) {
            doctors.push_back(Doctor(id, name, specialization, username, password));
        }
    }
    doctorFile.close();

    // Load appointments.
    ifstream appointmentFile("appointments.txt");
    while (getline(appointmentFile, line)) {
        string id, patientId, doctorId, date, time, status;
        stringstream record(line);

        if (getline(record, id, '|') &&
            getline(record, patientId, '|') &&
            getline(record, doctorId, '|') &&
            getline(record, date, '|') &&
            getline(record, time, '|') &&
            getline(record, status)) {
            appointments.push_back(
                Appointment(id, patientId, doctorId, date, time, status)
            );
        }
    }
    appointmentFile.close();
}

// Saves all data together before the application exits.
void saveAllData() {
    savePatients();
    saveDoctors();
    saveAppointments();
}


// ============================================================
// DISPLAY FUNCTIONS
// ============================================================

void showDoctors() {
    if (doctors.empty()) {
        cout << "\nNo doctors have been added yet.\n";
        return;
    }

    cout << "\n" << left << setw(12) << "Doctor ID"
         << setw(22) << "Name"
         << setw(22) << "Specialization" << "\n";
    cout << string(56, '-') << "\n";

    for (size_t i = 0; i < doctors.size(); i++) {
        displayUser(doctors[i]);
    }
}

void showPatients() {
    if (patients.empty()) {
        cout << "\nNo patients are registered yet.\n";
        return;
    }

    cout << "\n" << left << setw(12) << "Patient ID"
         << setw(22) << "Name"
         << setw(8) << "Age"
         << setw(16) << "Phone" << "\n";
    cout << string(58, '-') << "\n";

    for (size_t i = 0; i < patients.size(); i++) {
        displayUser(patients[i]);
    }
}

void showAllAppointments() {
    if (appointments.empty()) {
        cout << "\nNo appointments found.\n";
        return;
    }

    cout << "\n" << left << setw(12) << "App ID"
         << setw(14) << "Patient ID"
         << setw(14) << "Doctor ID"
         << setw(16) << "Date"
         << setw(14) << "Time"
         << "Status\n";
    cout << string(82, '-') << "\n";

    for (size_t i = 0; i < appointments.size(); i++) {
        appointments[i].displayDetails();
    }
}


// ============================================================
// PATIENT MODULE FUNCTIONS
// ============================================================

// Registers a patient and saves the new record.
void registerPatient() {
    cout << "\n--- Patient Registration ---\n";

    string name = getInput("Full name: ");
    string age = getInput("Age: ");
    string phone = getInput("Phone number: ");
    string username = getInput("Create username: ");
    string password = getInput("Create password: ");

    if (name.empty() || age.empty() || phone.empty() ||
        username.empty() || password.empty()) {
        cout << "All fields are required. Registration cancelled.\n";
        return;
    }

    if (containsSeparator(name) || containsSeparator(age) ||
        containsSeparator(phone) || containsSeparator(username) ||
        containsSeparator(password)) {
        cout << "The character | is not allowed in any field.\n";
        return;
    }

    // A username must be unique.
    for (size_t i = 0; i < patients.size(); i++) {
        if (patients[i].getUsername() == username) {
            cout << "This username is already registered.\n";
            return;
        }
    }

    string patientId = generateId('P', static_cast<int>(patients.size()) + 1);

    patients.push_back(
        Patient(patientId, name, age, phone, username, password)
    );

    savePatients();

    cout << "\nRegistration successful!\n";
    cout << "Your Patient ID is: " << patientId << "\n";
}

// Returns the index of the patient after successful login.
// Returns -1 if login fails.
int patientLogin() {
    cout << "\n--- Patient Login ---\n";

    string username = getInput("Username: ");
    string password = getInput("Password: ");

    for (size_t i = 0; i < patients.size(); i++) {
        if (patients[i].checkLogin(username, password)) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

// Shows only the appointments of the logged-in patient.
void viewPatientAppointments(const string& patientId) {
    bool found = false;

    cout << "\n--- My Appointments ---\n";
    cout << left << setw(12) << "App ID"
         << setw(14) << "Patient ID"
         << setw(14) << "Doctor ID"
         << setw(16) << "Date"
         << setw(14) << "Time"
         << "Status\n";

    for (size_t i = 0; i < appointments.size(); i++) {
        if (appointments[i].getPatientId() == patientId) {
            appointments[i].displayDetails();
            found = true;
        }
    }

    if (!found) {
        cout << "You do not have any appointments yet.\n";
    }
}


// ============================================================
// APPOINTMENT MODULE FUNCTIONS
// ============================================================

// A slot is available if no active booking exists for the same
// doctor, date and time. Cancelled bookings do not block a slot.
bool isSlotAvailable(const string& doctorId,
                     const string& date,
                     const string& time) {
    for (size_t i = 0; i < appointments.size(); i++) {
        if (appointments[i].getDoctorId() == doctorId &&
            appointments[i].getDate() == date &&
            appointments[i].getTime() == time &&
            appointments[i].isBooked()) {
            return false;
        }
    }

    return true;
}

// Books a time slot for the currently logged-in patient.
void bookAppointment(const string& patientId) {
    if (doctors.empty()) {
        cout << "\nNo doctors are available. Please contact the admin.\n";
        return;
    }

    cout << "\n--- Book an Appointment ---\n";
    showDoctors();

    string doctorId = getInput("\nEnter the Doctor ID: ");
    bool doctorExists = false;

    // Confirm that the entered doctor ID belongs to a registered doctor.
    for (size_t i = 0; i < doctors.size(); i++) {
        if (doctors[i].getId() == doctorId) {
            doctorExists = true;
            break;
        }
    }

    if (!doctorExists) {
        cout << "Doctor ID not found.\n";
        return;
    }

    string date = getInput("Enter appointment date (DD-MM-YYYY): ");

    if (date.empty() || containsSeparator(date)) {
        cout << "Please enter a valid date format.\n";
        return;
    }

    cout << "\nTime slots:\n";
    for (int i = 0; i < 4; i++) {
        cout << i + 1 << ". " << timeSlots[i] << "\n";
    }

    int selectedSlot = getChoice("Select a slot (1-4): ", 1, 4);
    string selectedTime = timeSlots[selectedSlot - 1];

    // Do not allow two active appointments for the same doctor's slot.
    if (!isSlotAvailable(doctorId, date, selectedTime)) {
        cout << "\nSorry, this slot is already booked.\n";
        cout << "Please select another time or date.\n";
        return;
    }

    string appointmentId =
        generateId('A', static_cast<int>(appointments.size()) + 1);

    appointments.push_back(
        Appointment(appointmentId, patientId, doctorId,
                    date, selectedTime, "Booked")
    );

    saveAppointments();

    cout << "\nAppointment booked successfully!\n";
    cout << "Appointment ID: " << appointmentId << "\n";
    cout << "Date: " << date << "\n";
    cout << "Time: " << selectedTime << "\n";
}

// Cancels an active appointment owned by the logged-in patient.
void cancelAppointment(const string& patientId) {
    cout << "\n--- Cancel Appointment ---\n";

    string appointmentId = getInput("Enter Appointment ID: ");

    for (size_t i = 0; i < appointments.size(); i++) {
        if (appointments[i].getId() == appointmentId &&
            appointments[i].getPatientId() == patientId &&
            appointments[i].isBooked()) {

            appointments[i].cancel();
            saveAppointments();

            cout << "Appointment cancelled successfully.\n";
            return;
        }
    }

    cout << "No active appointment with that ID was found in your account.\n";
}


// ============================================================
// PATIENT DASHBOARD
// ============================================================

void patientDashboard(int patientIndex) {
    string patientId = patients[patientIndex].getId();

    while (true) {
        cout << "\n========== PATIENT DASHBOARD ==========\n";
        cout << "Welcome, " << patients[patientIndex].getName() << "!\n";
        cout << "1. View doctors\n";
        cout << "2. Book appointment\n";
        cout << "3. View my appointments\n";
        cout << "4. Cancel appointment\n";
        cout << "5. Logout\n";

        int choice = getChoice("Enter your choice: ", 1, 5);

        if (choice == 1) {
            showDoctors();
        } else if (choice == 2) {
            bookAppointment(patientId);
        } else if (choice == 3) {
            viewPatientAppointments(patientId);
        } else if (choice == 4) {
            cancelAppointment(patientId);
        } else {
            cout << "Logged out successfully.\n";
            break;
        }
    }
}

void patientMenu() {
    while (true) {
        cout << "\n========== PATIENT MENU ==========\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Back to main menu\n";

        int choice = getChoice("Enter your choice: ", 1, 3);

        if (choice == 1) {
            registerPatient();
        } else if (choice == 2) {
            int index = patientLogin();

            if (index == -1) {
                cout << "Incorrect username or password.\n";
            } else {
                cout << "Login successful!\n";
                patientDashboard(index);
            }
        } else {
            break;
        }
    }
}


// ============================================================
// DOCTOR MODULE FUNCTIONS
// ============================================================

// Returns the doctor's vector index after successful login.
int doctorLogin() {
    cout << "\n--- Doctor Login ---\n";

    string username = getInput("Username: ");
    string password = getInput("Password: ");

    for (size_t i = 0; i < doctors.size(); i++) {
        if (doctors[i].checkLogin(username, password)) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

// Shows all appointments assigned to the logged-in doctor.
void viewDoctorAppointments(const string& doctorId) {
    bool found = false;

    cout << "\n--- My Scheduled Appointments ---\n";
    cout << left << setw(12) << "App ID"
         << setw(14) << "Patient ID"
         << setw(14) << "Doctor ID"
         << setw(16) << "Date"
         << setw(14) << "Time"
         << "Status\n";

    for (size_t i = 0; i < appointments.size(); i++) {
        if (appointments[i].getDoctorId() == doctorId) {
            appointments[i].displayDetails();
            found = true;
        }
    }

    if (!found) {
        cout << "No appointments are assigned to you.\n";
    }
}

void doctorMenu() {
    if (doctors.empty()) {
        cout << "\nNo doctors have been added by the admin yet.\n";
        return;
    }

    int doctorIndex = doctorLogin();

    if (doctorIndex == -1) {
        cout << "Incorrect doctor username or password.\n";
        return;
    }

    cout << "\nLogin successful. Welcome, Dr. "
         << doctors[doctorIndex].getName() << "!\n";

    while (true) {
        cout << "\n========== DOCTOR DASHBOARD ==========\n";
        cout << "1. View my details\n";
        cout << "2. View scheduled appointments\n";
        cout << "3. Logout\n";

        int choice = getChoice("Enter your choice: ", 1, 3);

        if (choice == 1) {
            displayUser(doctors[doctorIndex]);
        } else if (choice == 2) {
            viewDoctorAppointments(doctors[doctorIndex].getId());
        } else {
            cout << "Logged out successfully.\n";
            break;
        }
    }
}


// ============================================================
// ADMIN MODULE
// Team member: Vandana Papnoi
//
// Admin can add doctors and view system records.
// Demo credentials: admin / admin123
// ============================================================

void addDoctor() {
    cout << "\n--- Add New Doctor ---\n";

    string name = getInput("Doctor name: ");
    string specialization = getInput("Specialization: ");
    string username = getInput("Create username: ");
    string password = getInput("Create password: ");

    if (name.empty() || specialization.empty() ||
        username.empty() || password.empty()) {
        cout << "All fields are required. Doctor was not added.\n";
        return;
    }

    if (containsSeparator(name) || containsSeparator(specialization) ||
        containsSeparator(username) || containsSeparator(password)) {
        cout << "The character | is not allowed in any field.\n";
        return;
    }

    // Doctor usernames must also be unique.
    for (size_t i = 0; i < doctors.size(); i++) {
        if (doctors[i].getUsername() == username) {
            cout << "This doctor username already exists.\n";
            return;
        }
    }

    string doctorId = generateId('D', static_cast<int>(doctors.size()) + 1);

    doctors.push_back(
        Doctor(doctorId, name, specialization, username, password)
    );

    saveDoctors();

    cout << "\nDoctor added successfully!\n";
    cout << "Doctor ID: " << doctorId << "\n";
}

void adminMenu() {
    cout << "\n========== ADMIN LOGIN ==========\n";

    string username = getInput("Admin username: ");
    string password = getInput("Admin password: ");

    // This fixed login is for demonstration in the college project.
    if (username != "admin" || password != "admin123") {
        cout << "Incorrect admin username or password.\n";
        return;
    }

    cout << "\nAdmin login successful!\n";

    while (true) {
        cout << "\n========== ADMIN DASHBOARD ==========\n";
        cout << "1. Add doctor\n";
        cout << "2. View all doctors\n";
        cout << "3. View all patients\n";
        cout << "4. View all appointments\n";
        cout << "5. Logout\n";

        int choice = getChoice("Enter your choice: ", 1, 5);

        if (choice == 1) {
            addDoctor();
        } else if (choice == 2) {
            showDoctors();
        } else if (choice == 3) {
            showPatients();
        } else if (choice == 4) {
            showAllAppointments();
        } else {
            cout << "Logged out successfully.\n";
            break;
        }
    }
}


// ============================================================
// MAIN FUNCTION
// Connects the Patient, Doctor, Appointment and Admin modules.
// ============================================================

int main() {
    // Restore records saved during earlier runs.
    loadData();

    cout << "\n";
    cout << "===============================================\n";
    cout << "        SMART HEALTH APPOINTMENT SYSTEM        \n";
    cout << "===============================================\n";

    while (true) {
        cout << "\n=============== MAIN MENU ===============\n";
        cout << "1. Patient\n";
        cout << "2. Doctor\n";
        cout << "3. Admin\n";
        cout << "4. Exit\n";

        int choice = getChoice("Select your role: ", 1, 4);

        if (choice == 1) {
            patientMenu();
        } else if (choice == 2) {
            doctorMenu();
        } else if (choice == 3) {
            adminMenu();
        } else {
            saveAllData();
            cout << "\nAll records saved. Thank you for using the system!\n";
            break;
        }
    }

    return 0;
}
