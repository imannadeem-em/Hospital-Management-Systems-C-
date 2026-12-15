#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// -------------------- Validation Function --------------------
bool isValidName(const char* name) {
    for (int i = 0; name[i] != '\0'; ++i) {
        if (!(name[i] >= '0' && name[i] <= '9')) {
            return true;
        }
    }
    return false;
}
// -------------------- Base Abstract Class: Person --------------------
class Person {
protected:
    char name[50];
    int age;
public:
    Person() {
        strcpy(name, "None");
        age = 0;
    }

    virtual void display() const = 0;  // Pure virtual function
    const char* getName() const { return name; }
    int getAge() const { return age; }
};

// -------------------- Department Class --------------------
class Department {
private:
    char name[50];
public:
    Department() {
        strcpy(name, "None");
    }

    void setDepartmentName(const char* newName) {
        if (isValidName(newName))
            strcpy(name, newName);
        else
            cout << "Invalid Department Name! Only digits are not allowed.\n";
    }

    const char* getDepartmentName() const {
        return name;
    }
};

// -------------------- Doctor Class (Derived from Person) --------------------
class Doctor : public Person {
private:
    int id;
    Department* department;
public:
    Doctor() {
        id = 0;
        department = nullptr;
    }

    void assignDoctor(const char* docName, int docId, Department* dept) {
        if (isValidName(docName)) {
            strcpy(name, docName);
            id = docId;
            department = dept;
        } else {
            cout << "Invalid Doctor Name! Only digits are not allowed.\n";
        }
    }

    void display() const override {
        cout << "Doctor ID: " << id << ", Name: " << name
             << ", Department: " << (department ? department->getDepartmentName() : "None") << endl;
    }

    int getId() const { return id; }

    Department* getDepartment() const { return department; }

    const char* getDepartmentName() const {
        return department ? department->getDepartmentName() : "None";
    }

    bool isValid() const { return id != 0; }
};

// -------------------- Patient Class (Derived from Person) --------------------
class Patient : public Person {
private:
    Doctor* assignedDoctor;
public:
    Patient() {
        assignedDoctor = nullptr;
    }

    void registerPatient(const char* patName, int patAge, Doctor* doc) {
        if (isValidName(patName)) {
            strcpy(name, patName);
            age = patAge;
            assignedDoctor = doc;
        } else {
            cout << "Invalid Patient Name! Only digits are not allowed.\n";
        }
    }

    void display() const override {
        cout << "Patient Name: " << name << ", Age: " << age
             << ", Assigned Doctor: " << (assignedDoctor ? assignedDoctor->getName() : "None")
             << ", Department: " << (assignedDoctor ? assignedDoctor->getDepartmentName() : "None") << endl;
    }

    Doctor* getAssignedDoctor() const { return assignedDoctor; }

    bool isValid() const { return age > 0; }
};

// -------------------- Hospital System --------------------
class HospitalSystem {
private:
    Department departments[10];
    Doctor doctors[10];
    Patient patients[10];
    int deptCount = 0;
    int docCount = 0;
    int patCount = 0;

public:
    void addDepartment(const char* name) {
        if (deptCount < 10 && isValidName(name)) {
            departments[deptCount].setDepartmentName(name);
            deptCount++;
        } else {
            cout << "Error: Max departments reached or invalid name.\n";
        }
    }

    void addDoctor(const char* name, int id, int deptIndex) {
        if (docCount < 10 && deptIndex >= 0 && deptIndex < deptCount && isValidName(name)) {
            doctors[docCount].assignDoctor(name, id, &departments[deptIndex]);
            docCount++;
        } else {
            cout << "Error: Invalid department index or doctor name.\n";
        }
    }

    void addPatient(const char* name, int age, int docIndex) {
        if (patCount < 10 && docIndex >= 0 && docIndex < docCount && isValidName(name)) {
            patients[patCount].registerPatient(name, age, &doctors[docIndex]);
            patCount++;
        } else {
            cout << "Error: Invalid doctor index or patient name.\n";
        }
    }

    void showDoctors() const {
        for (int i = 0; i < docCount; ++i)
            doctors[i].display();  // Polymorphic call
    }

    void showPatients() const {
        for (int i = 0; i < patCount; ++i)
            patients[i].display();  // Polymorphic call
    }

    int getDepartmentCount() const { return deptCount; }
    int getDoctorCount() const { return docCount; }

    void saveData() {
        if (deptCount == 0 && docCount == 0 && patCount == 0) {
            cout << "Nothing to save. All lists are empty.\n";
            return;
        }

        ofstream out("hospital_data.txt");
        if (!out) {
            cout << "Error opening file for writing.\n";
            return;
        }

        out << "Departments :"<<deptCount << "\n";
        for (int i = 0; i < deptCount; ++i)
            out << i+1<<")"<<departments[i].getDepartmentName() << "\n";

        out << "Total Doctors"<<docCount << "\n";
        for (int i = 0; i < docCount; ++i) {
            out<< i+1<<")" << doctors[i].getName() << "\n";
            out << "ID :"<<doctors[i].getId() << "\n";
            for (int j = 0; j < deptCount; ++j) {
                if (departments[j].getDepartmentName() == doctors[i].getDepartment()->getDepartmentName()) {
                    out <<"DepartmentNo. :" <<1+j << "\n";
                    break;
                }
            }
        }

        out<<"Total Patients:" << patCount << "\n";
        for (int i = 0; i < patCount; ++i) {
            out<< i+1<<")" << patients[i].getName() << "\n";
            out <<"Age:" <<patients[i].getAge() << "\n";
            for (int j = 0; j < docCount; ++j) {
                if (strcmp(doctors[j].getName(), patients[i].getAssignedDoctor()->getName()) == 0) {
                    out <<"DoctorNo:"<< 1+j << "\n";
                    break;
                }
            }
        }

        out.close();
        cout << "Data saved successfully.\n";
    }

    void loadData() {
        ifstream in("hospital_data.txt");
        if (!in) {
            cout << "File not found.\n";
            return;
        }

        in >> deptCount;
        in.ignore();
        for (int i = 0; i < deptCount; ++i) {
            char dname[50];
            in.getline(dname, 50);
            departments[i].setDepartmentName(dname);
        }

        in >> docCount;
        in.ignore();
        for (int i = 0; i < docCount; ++i) {
            char docName[50];
            int id, deptIndex;
            in.getline(docName, 50);
            in >> id >> deptIndex;
            in.ignore();
            if (deptIndex >= 0 && deptIndex < deptCount)
                doctors[i].assignDoctor(docName, id, &departments[deptIndex]);
        }

        in >> patCount;
        in.ignore();
        for (int i = 0; i < patCount; ++i) {
            char patName[50];
            int age, docIndex;
            in.getline(patName, 50);
            in >> age >> docIndex;
            in.ignore();
            if (docIndex >= 0 && docIndex < docCount)
                patients[i].registerPatient(patName, age, &doctors[docIndex]);
        }

        in.close();
        cout << "Data loaded successfully.\n";
    }
};

// -------------------- MAIN --------------------
int main() {
    HospitalSystem hospital;
    int choice;

    cout << "-----------------------------------------------" << endl;
    cout << "\t\tUMT Hospital" << endl;
    cout << "-----------------------------------------------";

    do {
        cout << "\n--- Hospital Management System ---\n";
        cout << "1. Add Department\n";
        cout << "2. Add Doctor\n";
        cout << "3. Add Patient\n";
        cout << "4. Show Doctors\n";
        cout << "5. Show Patients\n";
        cout << "6. Save Data\n";
        cout << "7. Load Data\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            char dname[50];
            cout << "Enter Department Name: ";
            cin.getline(dname, 50);
            hospital.addDepartment(dname);
        } else if (choice == 2) {
            char dname[50];
            int id, deptIndex;
            cout << "Enter Doctor Name: ";
            cin.getline(dname, 50);
            cout << "Enter Doctor ID: ";
            cin >> id;
            cout << "Enter Department Index (0-" << hospital.getDepartmentCount() - 1 << "): ";
            cin >> deptIndex;
            cin.ignore();
            hospital.addDoctor(dname, id, deptIndex);
        } else if (choice == 3) {
            char pname[50];
            int age, docIndex;
            cout << "Enter Patient Name: ";
            cin.getline(pname, 50);
            cout << "Enter Age: ";
            cin >> age;
            cout << "Enter Doctor Index (0-" << hospital.getDoctorCount() - 1 << "): ";
            cin >> docIndex;
            cin.ignore();
            hospital.addPatient(pname, age, docIndex);
        } else if (choice == 4) {
            hospital.showDoctors();
        } else if (choice == 5) {
            hospital.showPatients();
        } else if (choice == 6) {
            hospital.saveData();
        } else if (choice == 7) {
            hospital.loadData();
        }
    } while (choice != 0);

    return 0;
}
