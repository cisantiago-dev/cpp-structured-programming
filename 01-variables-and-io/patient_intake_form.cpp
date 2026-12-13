// patient_intake_form.cpp
// Purpose: Register a patient's basic data and calculate BMI.
// Topic: Variables, input/output, <iomanip> formatting and <cmath>.
// Author: Cristian Ivan Santiago | Date: 2026-12-12

#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
using namespace std;

int main() {
    string fullName;
    int age = 0;
    double weightKg=0.0;
    double heightM=0.0;

    // Header
    cout <<"================================\n";
    cout <<"   PATIENT INTAKE FORM - CLINIC\n";
    cout <<"================================\n";

    // Input
    cout <<"Full Name: ";
    getline(cin, fullName); // allows spaces in the name

    cout <<"Age: ";
    cin >> age;

    cout <<"Weight (kg): ";
    cin >> weightKg;

    cout <<"Height (m): ";
    cin >> heightM;

    // Compute BMI = weight / height^2
    double bmi = weightKg / pow(heightM, 2);

    // Output report (aligned columns)
    cout <<"================================\n";
    cout <<"   PATIENT INTAKE REPORT\n";
    cout <<"================================\n";
    cout << left <<setw(10) << "Name" <<": " << fullName << "\n";
    cout << left <<setw(10) << "Age" <<": " << age << " years\n";
    cout << left <<setw(10) << "Weight" <<": " << fixed << setprecision(1) << weightKg << "\n";
    cout << left <<setw(10) << "Height" <<": " << fixed << setprecision(2) << heightM << "\n";

    cout <<"================================\n";

    cout << left <<setw(10) << "BMI" <<": " << fixed << setprecision(2) << bmi << "\n";

    cout <<"================================\n";
    cout <<"Note: BMI classification will be added\n";
    cout <<"in the conditionals module\n";
    cout <<"================================\n";

    return 0;

}