#include <iostream>
#include <string>
#include <exception>
using namespace std;

// =========================
// Custom Exception Classes
// =========================
class InvalidEmployeeNumber : public exception {
public:
    const char* what() const noexcept override {
        return "Employee number must be between 0 and 9999.";
    }
};

class InvalidShift : public exception {
public:
    const char* what() const noexcept override {
        return "Shift must be 1 (Day) or 2 (Night).";
    }
};

class InvalidPayRate : public exception {
public:
    const char* what() const noexcept override {
        return "Hourly pay rate must be non-negative.";
    }
};

// =========================
// Base Class: Employee
// =========================
class Employee {
protected:
    string name;
    int employeeNumber;
    string hireDate;

public:
    Employee(const string& n, int empNum, const string& hireD) {
        if (empNum < 0 || empNum > 9999) throw InvalidEmployeeNumber();
        name = n;
        employeeNumber = empNum;
        hireDate = hireD;
    }

    // Accessors
    string getName() const { return name; }
    int getEmployeeNumber() const { return employeeNumber; }
    string getHireDate() const { return hireDate; }

    // Mutators (with validation where appropriate)
    void setName(const string& n) { name = n; }
    void setEmployeeNumber(int empNum) {
        if (empNum < 0 || empNum > 9999) throw InvalidEmployeeNumber();
        employeeNumber = empNum;
    }
    void setHireDate(const string& hireD) { hireDate = hireD; }

    void printEmployee() const {
        cout << "Name: " << name
            << "\nEmployee Number: " << employeeNumber
            << "\nHire Date: " << hireDate << '\n';
    }
};

// ==================================
// Derived Class: ProductionWorker
// ==================================
class ProductionWorker : public Employee {
protected:
    int shift;          // 1 = Day, 2 = Night
    double hourlyPayRate;

public:
    ProductionWorker(const string& n, int empNum, const string& hireD,
        int s, double payRate)
        : Employee(n, empNum, hireD) {
        if (s != 1 && s != 2) throw InvalidShift();
        if (payRate < 0) throw InvalidPayRate();
        shift = s;
        hourlyPayRate = payRate;
    }

    // Accessors
    int getShift() const { return shift; }
    double getHourlyPayRate() const { return hourlyPayRate; }

    // Mutators (with validation)
    void setShift(int s) {
        if (s != 1 && s != 2) throw InvalidShift();
        shift = s;
    }
    void setHourlyPayRate(double rate) {
        if (rate < 0) throw InvalidPayRate();
        hourlyPayRate = rate;
    }

    void printProductionWorker() const {
        printEmployee();
        cout << "Shift: " << (shift == 1 ? "Day" : "Night")
            << "\nHourly Pay Rate: $" << hourlyPayRate << '\n';
    }
};

// ==================================
// Derived Class: ShiftSupervisor
// ==================================
class ShiftSupervisor : public Employee {
private:
    double annualSalary;
    double annualProductionBonus;

public:
    ShiftSupervisor(const string& n, int empNum, const string& hireD,
        double salary, double bonus)
        : Employee(n, empNum, hireD), annualSalary(salary), annualProductionBonus(bonus) {
    }

    // Accessors
    double getAnnualSalary() const { return annualSalary; }
    double getAnnualProductionBonus() const { return annualProductionBonus; }

    // Mutators
    void setAnnualSalary(double salary) { annualSalary = salary; }
    void setAnnualProductionBonus(double bonus) { annualProductionBonus = bonus; }

    void printShiftSupervisor() const {
        printEmployee();
        cout << "Annual Salary: $" << annualSalary
            << "\nAnnual Production Bonus: $" << annualProductionBonus << '\n';
    }
};

// ==================================
// Derived Class: TeamLeader
// ==================================
class TeamLeader : public ProductionWorker {
private:
    double monthlyBonus;
    int requiredTrainingHours;
    int attendedTrainingHours;

public:
    TeamLeader(const string& n, int empNum, const string& hireD,
        int s, double payRate, double bonus,
        int reqTraining, int attendedTraining)
        : ProductionWorker(n, empNum, hireD, s, payRate),
        monthlyBonus(bonus),
        requiredTrainingHours(reqTraining),
        attendedTrainingHours(attendedTraining) {
    }

    // Accessors
    double getMonthlyBonus() const { return monthlyBonus; }
    int getRequiredTrainingHours() const { return requiredTrainingHours; }
    int getAttendedTrainingHours() const { return attendedTrainingHours; }

    // Mutators
    void setMonthlyBonus(double bonus) { monthlyBonus = bonus; }
    void setRequiredTrainingHours(int req) { requiredTrainingHours = req; }
    void setAttendedTrainingHours(int att) { attendedTrainingHours = att; }

    void printTeamLeader() const {
        printProductionWorker();
        cout << "Monthly Bonus: $" << monthlyBonus
            << "\nRequired Training Hours: " << requiredTrainingHours
            << "\nAttended Training Hours: " << attendedTrainingHours << '\n';
    }
};

// ==================================
// Menu-Driven Client Program
// ==================================
int main() {
    while (true) {
        cout << "\nChoose employee type:\n"
            << "1. Production Worker\n"
            << "2. Shift Supervisor\n"
            << "3. Team Leader\n"
            << "4. Exit\n> ";
        int choice;
        if (!(cin >> choice)) {
            cout << "Invalid input. Exiting.\n";
            return 0;
        }
        if (choice == 4) break;

        string name, hireDate;
        int empNum;

        try {
            cout << "Enter name: ";
            cin >> ws; // consume any leading whitespace
            getline(cin, name);

            cout << "Enter employee number (0–9999): ";
            cin >> empNum;

            cout << "Enter hire date: ";
            cin >> ws;
            getline(cin, hireDate);

            if (choice == 1) {
                int shift;
                double payRate;

                cout << "Enter shift (1=Day, 2=Night): ";
                cin >> shift;
                cout << "Enter hourly pay rate: ";
                cin >> payRate;

                ProductionWorker pw(name, empNum, hireDate, shift, payRate);
                cout << "\nRecord:\n";
                pw.printProductionWorker();

            }
            else if (choice == 2) {
                double salary, bonus;

                cout << "Enter annual salary: ";
                cin >> salary;
                cout << "Enter annual production bonus: ";
                cin >> bonus;

                ShiftSupervisor ss(name, empNum, hireDate, salary, bonus);
                cout << "\nRecord:\n";
                ss.printShiftSupervisor();

            }
            else if (choice == 3) {
                int shift;
                double payRate, bonus;
                int reqHours, attendedHours;

                cout << "Enter shift (1=Day, 2=Night): ";
                cin >> shift;
                cout << "Enter hourly pay rate: ";
                cin >> payRate;
                cout << "Enter monthly bonus: ";
                cin >> bonus;
                cout << "Enter required training hours: ";
                cin >> reqHours;
                cout << "Enter attended training hours: ";
                cin >> attendedHours;

                TeamLeader tl(name, empNum, hireDate, shift, payRate, bonus, reqHours, attendedHours);
                cout << "\nRecord:\n";
                tl.printTeamLeader();

            }
            else {
                cout << "Invalid choice.\n";
            }
        }
        catch (const InvalidEmployeeNumber& e) {
            cout << "Error: " << e.what() << "\nPlease correct and try again.\n";
        }
        catch (const InvalidShift& e) {
            cout << "Error: " << e.what() << "\nPlease correct and try again.\n";
        }
        catch (const InvalidPayRate& e) {
            cout << "Error: " << e.what() << "\nPlease correct and try again.\n";
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << "\nPlease correct and try again.\n";
        }
    }

    cout << "Goodbye.\n";
    return 0;
}