#include <iostream>
#include <fstream>
using namespace std;


//person base class is inherited by doctor class and patient class
class person {
    protected:
        string name; // Shared attribute for name
    
    public:
        person(){
            name = "";
        }
    
        void set_name(const string &new_name) {
            name = new_name;
        }
    
        string get_name(){
            return name;
        }
    
        ~person() {}
    };

//derived doctor class
class doctor : public person {
    int id;
    string speciality;
    string phone;
    bool availability;

    public:
        doctor(){                                   //constructor here
            id = 0;
            speciality = "";
            phone = "";
            availability = 0;
        }

        void add_doctor(){
            cout << "Enter doctor id: ";
            cin >> id;
            cout << "Enter doctor name: ";
            getline(cin >> ws, name);
            cout << "Enter speciality: ";
            getline(cin >> ws, speciality);
            cout << "Enter phone: ";
            getline(cin >> ws, phone);
            cout << "Availibility status (1 = Yes, 0 = No): ";
            cin >> availability;

        }

        void display_doctor(){
            cout << "ID: " << id << endl;
            cout << "Name: " << name << endl;
            cout << "Speciality: " << speciality << endl;
            cout << "Phone: " << phone << endl;
            cout << "Availability: " << availability << endl << endl;


        }

        void update_status(){
            cout << "Set availability status\n";
            cout << "1 = Available 0 = Not available\n";
            cin >> availability;
            cout << "Success!\n\n";
        }

        void is_available(){
            if(availability == 1){
                cout << "Doctor is available.\n\n";
            }
            else{
                cout << "Doctor is unavailable.\n\n";
            }
        }

        int get_id() const { // returns the id for use in external functions
            return id;
        }
        ~doctor() {}

};

//derived patient class
class patient : public person {
    int id;
    int age;
    string gender;

public:
    patient(){                      //constructor here
        id = 0;
        age = 0;
        gender = "";
    }

    void add_patient() {
        cout << "Enter patient ID: ";
        cin >> id;
        cout << "Enter patient name: ";
        getline(cin >> ws, name);
        cout << "Enter patient age: ";
        cin >> age;
        cout << "Enter patient gender: ";
        cin >> gender;
    }

    void display_patient() const {
        cout << "Patient ID: " << id << ", Name: " << name << ", Age: " << age << ", Gender: " << gender;
    }

    void remove_patient() {
        id = 0;
        name = "";
        age = 0;
        gender = "";
    }

    int get_id() const { 
        return id;
    }

    ~patient(){

    }
};

//appointment class
class appointment
{ 
    int appointment_id;
    int patient_id;
    int doctor_id;
    string date;
    string time;
    string status;

public:
    appointment(){
        appointment_id = 0;
        patient_id = 0;
        doctor_id = 0;
        date = "";
        time = "";
        status = "";
    }


    void save_to_file(const string &filename) const {
        ofstream file(filename, ios::app); // Open file in append mode
        if (file.is_open()) {
            file << "Appointment ID: " << appointment_id << endl;
            file << "Patient ID: " << patient_id << endl;
            file << "Doctor ID: " << doctor_id << endl;
            file << "Date: " << date << endl;
            file << "Time: " << time << endl;
            file << "Status: " << status << endl;
            file << "--------------------------" << endl;
            file.close();
            cout << "Appointment details saved to file successfully.\n";
        } else {
            cout << "Error: Unable to open file.\n";
        }
    }

    void new_appointment(doctor (&doctors)[20], int doc_count, patient (&patients)[40], int patient_count) {
        cout << "Enter appointment ID: ";
        cin >> appointment_id;
    
        // Validate doctor ID
        cout << "Enter doctor ID: ";
        cin >> doctor_id;
        bool doctor_found = false;
        
        for (int i = 0; i < doc_count; i++) {
            if (doctors[i].get_id() == doctor_id) {
                doctor_found = true;
                break;
            }
        }
        if (!doctor_found) {
            cout << "Error: Doctor with ID " << doctor_id << " does not exist.\n";
            return;
        }
    
        // Validate patient ID
        cout << "Enter patient ID (1-40): ";
        cin >> patient_id;
        bool patient_found = false;
        for (int i = 0; i < patient_count; i++) {
            if (patients[i].get_id() == patient_id) {
                patient_found = true;
                break;
            }
        }
        if (!patient_found) {
            cout << "Error: Patient with ID " << patient_id << " does not exist.\n";
            return;
        }
    
        if (doctor_found && patient_found) {
            // Proceed with appointment creation if both IDs are valid
            cout << "Enter date: ";
            getline(cin >> ws, date);
            cout << "Enter time: ";
            getline(cin >> ws, time);
            cout << "Enter reason for appointment: ";
            getline(cin >> ws, status);
    
            cout << "Appointment created successfully!\n";
    
            // Save appointment details to file
            save_to_file("appointments.txt");
        }
    }
    void view_appointment() //To view all appointments
    {
       
            cout << "Appointment id: "<< appointment_id << endl;
            cout << "Patient id: "<< patient_id << endl;
            cout << "Doctor id: "<< doctor_id << endl;
            cout << "Date: "<< date << endl;
            cout << "Time: "<< time << endl;
            cout << "Status: "<< status << endl;
    
    }
    void cancel() //Cancel existing appointment
    {
        appointment_id=0;
        patient_id=0;
        doctor_id=0;
        date="";
        time="";
        status="";
    }

    int get_appointment_id() const {
        return appointment_id;
    }


    ~appointment(){
        
    }



};



void doctor_management(doctor doc[], int &doc_count);
void patient_management(patient patients[], int &patient_count);
void appointment_menu(appointment (&appointments)[40], int &count, doctor (&doctors)[20], int &doc_count, patient (&patients)[40], int &patient_count);

int main(){
    //array of doctor objects
    doctor doctors[20];
    int doctor_count = 0;

    //array of patient objects
    patient patients[40];
    int patient_count = 0;

    //array of appointment objects
    appointment appointments[40];
    int appointment_count = 0;

   bool(running) = true;
   while(running){
        cout << "******WELCOME TO HOSPITAL MANAGEMENT SYSTEM******\n";
        cout << "Select an option: \n1 = Doctor Management\n2 = Patient Management\n3 = Appointment Management\n4 = Exit\n";
        int choice;
        cin >> choice;
        switch(choice){
            case 1: doctor_management(doctors, doctor_count);
                    break;
            case 2: patient_management(patients, patient_count);
                    break;
            case 3: appointment_menu(appointments, appointment_count, doctors, doctor_count, patients, patient_count);
                    break;
            case 4: cout << "Thank you! Exiting...\n";
                    running = false;
                    break;
            default: cout << "Invalid input. Try again!\n";
                     break;
        }
    }

    return 0;
}


void doctor_management(doctor doc[], int &doc_count){
    bool running  = true;
    while(running){
        cout << "******DOCTOR MANAGEMENT PORTAL******\n";
        int choice;
        cout << "Select an option: \n";
        cout << "1 = Add a doctor\n2 = Display doctor details\n3 = Check availability\n4 = Update availability status\n5 = Exit\n";
        cin >> choice;
        switch(choice){
            case 1: if(doc_count < 20){
                    doc[doc_count].add_doctor();
                    doc_count++;
                    } else{
                        cout << "Doctor list is full\n";
                    }
                    break;
                    

            case 2: if(doc_count == 0){
                    cout << "No doctors available\n";
                    } else{
                        int temp_id;
                        cout << "Enter doctor ID (1-20): ";
                        cin >> temp_id;

                        // Search for the doctor by ID
                        bool found = false;
                        for (int i = 0; i < doc_count; i++) {
                            if (doc[i].get_id() == temp_id) {
                                doc[i].display_doctor();
                                found = true;
                                break;
                            }
                        }
                        if (!found) {
                            cout << "Doctor with ID " << temp_id << " not found.\n";
                        }
                    }
                    break;


            case 3: if(doc_count == 0){
                    cout << "No doctors available\n";
                    } else{
                        int temp_id;
                        cout << "Enter doctor ID (1-20): ";
                        cin >> temp_id;
                        
                        // Search for the doctor by ID
                        bool found = false;
                        for (int i = 0; i < doc_count; i++) {
                            if (doc[i].get_id() == temp_id) {
                                doc[i].is_available();
                                found = true;
                                break;
                            }
                        }
                        if (!found) {
                            cout << "Doctor with ID " << temp_id << " not found.\n";
                        }
                    }
                    break;


            case 4: if(doc_count == 0){
                    cout << "No doctors available\n";
                    } else{
                        int temp_id;
                        cout << "Enter doctor ID (1-20): ";
                        cin >> temp_id;
                        
                        // Search for the doctor by ID
                        bool found = false;
                        for (int i = 0; i < doc_count; i++) {
                            if (doc[i].get_id() == temp_id) {
                                doc[i].update_status();
                                found = true;
                                break;
                            }
                        }
                        if (!found) {
                            cout << "Doctor with ID " << temp_id << " not found.\n";
                        }
                    }
                    break;

            case 5: cout << "Thank you!";
                    running  = false;
                    break;
            
            default: cout << "Invalid input. Try again!.\n";
                     break;
        }   


    }
}

void patient_management(patient patients[], int &patient_count) {
    bool running = true;
    while (running) {
        cout << "\n****** PATIENT MANAGEMENT ******\n";
        cout << "1. Add Patient\n2. Display Patients\n3. Remove Patient\n4. Exit\n";
        int choice;
        cin >> choice;

        switch (choice) {
            case 1:
                    if (patient_count < 40) {
                        patients[patient_count].add_patient();
                        patient_count++;
                    } else {
                        cout << "Patient list is full.\n";
                    }
                    break;


            case 2:
                    if (patient_count == 0) {
                        cout << "No patients available.\n";
                    } else {
                        int temp_id;
                        cout << "Enter patient ID: ";
                        cin >> temp_id;

                        // Searching for the patient by ID
                        bool found = false;
                        for (int i = 0; i < patient_count; i++) {
                            if (patients[i].get_id() == temp_id) {
                                patients[i].display_patient();
                                found = true;
                                break;
                            }
                        }
                        if (!found) {
                            cout << "Patient with ID " << temp_id << " not found.\n";
                        }
                    }
                    break;


            case 3: 
                    if (patient_count == 0) {
                        cout << "No patients available.\n";
                    } else {
                        int temp_id;
                        cout << "Enter patient ID to remove: ";
                        cin >> temp_id;

                        // Searching for the patient by ID
                        bool found = false;
                        for (int i = 0; i < patient_count; i++) {
                            if (patients[i].get_id() == temp_id) {
                                patients[i].remove_patient();
                                // Shifting remaining patients to fill the gap
                                for (int j = i; j < patient_count - 1; j++) {
                                    patients[j] = patients[j + 1];
                                }
                                patient_count--;
                                cout << "Patient removed successfully.\n";
                                found = true;
                                break;
                            }
                        }
                        if (!found) {
                            cout << "Patient with ID " << temp_id << " not found.\n";
                        }
                    }
                    break;
            case 4:
                running = false;
                break;


            default:
                cout << "Invalid choice. Try again.\n";
                break;
        }
    }
}

void appointment_menu(appointment (&appointments)[40], int &count, doctor (&doctors)[20], int &doc_count, patient (&patients)[40], int &patient_count){
    bool running = true;
    while (running) {
        cout << "\n****** APPOINTMENT MENU ******\n";
        cout << "1. Add Appointment\n2. View Appointment\n3. Cancel Appointment\n4. Exit\n";
        int choice;
        cin >> choice;

        switch (choice) {
            case 1:
                if (count < 40) {
                    appointments[count].new_appointment(doctors, doc_count, patients, patient_count);
                    count++;
                } else {
                    cout << "Appointment list is full.\n";
                }
                break;

            case 2: {
                if (count == 0) {
                    cout << "No appointments available.\n";
                } else {
                    int temp_id;
                    cout << "Enter appointment ID: ";
                    cin >> temp_id;

                    // Searching for the appointment by ID
                    bool found = false;
                    for (int i = 0; i < count; i++) {
                        if (appointments[i].get_appointment_id() == temp_id) {
                            appointments[i].view_appointment();
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        cout << "Appointment with ID " << temp_id << " not found.\n";
                    }
                }
                break;
            }

            case 3: {
                if (count == 0) {
                    cout << "No appointments available.\n";
                } else {
                    int temp_id;
                    cout << "Enter appointment ID to cancel: ";
                    cin >> temp_id;

                    // Search for the appointment by ID
                    bool found = false;
                    for (int i = 0; i < count; i++) {
                        if (appointments[i].get_appointment_id() == temp_id) {
                            appointments[i].cancel();
                            // Shifting remaining appointments to fill the gap here
                            for (int j = i; j < count - 1; j++) {
                                appointments[j] = appointments[j + 1];
                            }
                            count--;
                            cout << "Appointment canceled successfully.\n";
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        cout << "Appointment with ID " << temp_id << " not found.\n";
                    }
                }
                break;
            }

            case 4:
                running = false;
                break;

            default:
                cout << "Invalid choice. Try again.\n";
                break;
        }
    }
}