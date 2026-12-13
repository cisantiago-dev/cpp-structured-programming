// loan_payment_estimate.cpp
// Purpose: Estimate the fixed monthly payment for a loan
// Topic: Variables, input/output, <iomanip> formatting and <cmath>.
// Author: Cristian Ivan Santiago | Date: 2026-12-13    

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main() {
    double principal = 0.0;
    double annualRate = 0.0;
    double monthlyRate; 
    double payment;

    int years = 0;
    int totalMonths;



    // Header
    cout <<"\n=====================================\n";
    cout <<"      LOAN PAYMENT ESTIMATOR\n";
    cout <<"=====================================\n";

    // Input
    cout << "Enter loan amount: $";
    cin >> principal;

    cout << "Enter annual interest rate (e.g, 5.5): ";
    cin >> annualRate;

    cout << "Enter term in years: ";
    cin >> years;

    // Compute monthly rate and total number of months
    monthlyRate = (annualRate / 100) / 12;
    totalMonths = years * 12;

    // Compute monthly payment using the amortization formula
    payment = principal * (monthlyRate * pow(1.0 + monthlyRate, totalMonths)) / (pow(1.0 + monthlyRate, totalMonths) - 1.0);

    // out report
    cout <<"\n=====================================\n";
    cout <<"       LOAN PAYMENT ESTIMATOR\n";
    cout <<"=====================================\n";
    
    cout << left << setw(12) << "Loan Amount" << ": $" << fixed << setprecision(2) << principal << "\n";
    cout << left << setw(12) << "Annual Rate" << ": " << fixed << setprecision(2) << annualRate << "%\n";
    cout << left << setw(12) << "Term" << ": " << years << " years (" << totalMonths << " months)\n";
    cout << "-------------------------------------\n";
    cout << left << setw(12) << "Monthly Pay" << ": $" << fixed << setprecision(2) << payment << "\n";
    cout << "=====================================\n";

    return 0;
    
}