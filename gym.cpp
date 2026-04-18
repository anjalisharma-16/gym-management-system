#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

void clearInput() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// MEMBER 
class Member {
public:
    int id;
    string name;
    int age;
    string membershipType;
    int monthsLeft;

    Member(int i, string n, int a, string m, int mo)
        : id(i), name(n), age(a), membershipType(m), monthsLeft(mo) {}

    void displayRow() const {
        cout << left << setw(5) << id
             << setw(20) << name
             << setw(6) << age
             << setw(15) << membershipType
             << setw(12) << (to_string(monthsLeft) + "mo") << '\n';
    }
};

// EQUIPMENT 
class Equipment {
public:
    string name;
    string condition;

    Equipment(string n, string c) : name(n), condition(c) {}
};

//  SYSTEM 
class GymManagement {
    vector<Member> members;
    vector<Equipment> equipments;
    int nextId = 1;

    int findMemberIndex(int id) {
        for (int i = 0; i < members.size(); i++)
            if (members[i].id == id) return i;
        return -1;
    }

public:
    //  MEMBER FUNCTIONS 
    void addMember() {
        string name, type;
        int age, months;

        clearInput();
        cout << "Enter member name: ";
        getline(cin, name);

        cout << "Enter age: ";
        cin >> age;

        clearInput();
        cout << "Enter membership type (Monthly / Yearly): ";
        getline(cin, type);

        cout << "Enter months left for membership: ";
        cin >> months;

        members.emplace_back(nextId++, name, age, type, months);
        cout << "Member added successfully.\n";
    }

    void displayMembers() {
        if (members.empty()) {
            cout << "No members found.\n";
            return;
        }

        cout << left << setw(5) << "ID"
             << setw(20) << "Name"
             << setw(6) << "Age"
             << setw(15) << "Membership"
             << setw(12) << "Months Left\n";

        cout << string(60, '-') << '\n';

        for (auto &m : members)
            m.displayRow();
    }

    void searchMember() {
        int id;
        cout << "Enter Member ID: ";
        cin >> id;

        int idx = findMemberIndex(id);
        if (idx == -1) {
            cout << "Member not found.\n";
            return;
        }

        auto &m = members[idx];
        cout << "Name: " << m.name << "\nAge: " << m.age
             << "\nMembership: " << m.membershipType
             << "\nMonths Left: " << m.monthsLeft << '\n';
    }

    void updateMember() {
        int id;
        cout << "Enter ID: ";
        cin >> id;

        int idx = findMemberIndex(id);
        if (idx == -1) {
            cout << "Member not found.\n";
            return;
        }

        Member &m = members[idx];
        string temp;

        clearInput();
        cout << "New name (blank = same): ";
        getline(cin, temp);
        if (!temp.empty()) m.name = temp;

        cout << "New age (0 = same): ";
        int a;
        cin >> a;
        if (a > 0) m.age = a;

        clearInput();
        cout << "New membership (blank = same): ";
        getline(cin, temp);
        if (!temp.empty()) m.membershipType = temp;

        cout << "New months (-1 = same): ";
        int mo;
        cin >> mo;
        if (mo >= 0) m.monthsLeft = mo;

        cout << "Updated successfully.\n";
    }

    void deleteMember() {
        int id;
        cout << "Enter ID: ";
        cin >> id;

        int idx = findMemberIndex(id);
        if (idx == -1) {
            cout << "Member not found.\n";
            return;
        }

        members.erase(members.begin() + idx);
        cout << "Deleted successfully.\n";
    }

    //  EQUIPMENT 
    void addEquipment() {
        string name, condition;
        clearInput();

        cout << "Enter equipment name: ";
        getline(cin, name);

        cout << "Enter condition: ";
        getline(cin, condition);

        equipments.emplace_back(name, condition);
        cout << "Equipment added.\n";
    }

    void displayEquipments() {
        if (equipments.empty()) {
            cout << "No equipment found.\n";
            return;
        }

        for (auto &e : equipments)
            cout << "Name: " << e.name << " | Condition: " << e.condition << '\n';
    }

    void deleteEquipment() {
        string name;
        clearInput();
        cout << "Enter equipment name to delete: ";
        getline(cin, name);

        for (int i = 0; i < equipments.size(); i++) {
            if (equipments[i].name == name) {
                equipments.erase(equipments.begin() + i);
                cout << "Deleted.\n";
                return;
            }
        }
        cout << "Not found.\n";
    }

    // REPORT 
    void generateReport() {
        int monthly = 0, yearly = 0, expiring = 0;

        for (auto &m : members) {
            if (m.membershipType == "Monthly") monthly++;
            else if (m.membershipType == "Yearly") yearly++;
            if (m.monthsLeft <= 1) expiring++;
        }

        cout << "\n--- Gym Report ---\n";
        cout << "Total Members: " << members.size() << '\n';
        cout << "Monthly: " << monthly << "\nYearly: " << yearly << '\n';
        cout << "Expiring Soon: " << expiring << '\n';

        int repair = 0;
        for (auto &e : equipments)
            if (e.condition == "Needs Repair") repair++;

        cout << "Total Equipment: " << equipments.size() << '\n';
        cout << "Needs Repair: " << repair << '\n';
    }

    // FITNESS 
    void fitnessSuggestion() {
        int id;
        cout << "Enter Member ID: ";
        cin >> id;

        int idx = findMemberIndex(id);
        if (idx == -1) {
            cout << "Not found.\n";
            return;
        }

        auto &m = members[idx];

        cout << "\nSuggestion for " << m.name << ":\n";

        if (m.age < 25)
            cout << "HIIT + Strength\n";
        else if (m.age <= 40)
            cout << "Cardio + Strength\n";
        else
            cout << "Light cardio + flexibility\n";

        if (m.monthsLeft <= 1)
            cout << "Membership expiring soon!\n";
    }
};

// MAIN
int main() {
    GymManagement gym;
    int choice;

    do {
        cout << "\n====== GYM MANAGEMENT SYSTEM ======\n";
        cout << "1 - Add Member\n";
        cout << "2 - Display All Members\n";
        cout << "3 - Search Member\n";
        cout << "4 - Update Member\n";
        cout << "5 - Delete Member\n";
        cout << "6 - Add Equipment\n";
        cout << "7 - Display Equipment\n";
        cout << "8 - Delete Equipment\n";
        cout << "9 - Generate Gym Report\n";
        cout << "10 - Fitness Suggestion\n";
        cout << "11 - Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice) {
            case 1: gym.addMember(); break;
            case 2: gym.displayMembers(); break;
            case 3: gym.searchMember(); break;
            case 4: gym.updateMember(); break;
            case 5: gym.deleteMember(); break;
            case 6: gym.addEquipment(); break;
            case 7: gym.displayEquipments(); break;
            case 8: gym.deleteEquipment(); break;
            case 9: gym.generateReport(); break;
            case 10: gym.fitnessSuggestion(); break;
        }

    } while (choice != 11);

    cout << "Exiting program.\n";
    return 0;
}