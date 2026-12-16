/**
 * @file atm_cash_dispenser.cpp
 * brief Optimizes bill dispensin for an ATM using greedy integer arithmetic.
 * 
 * Problem: ATMs hold a finite amount of physical cash. Dispensing high volumes
 * of small bills depletes inventory rapidly and increases restocking costs.
 * Solution: Computes the minimum number of USD bills ($100, $50, $20, $10, $5)
 * required to fulfill a withdrawal request using sequential division and modulo
 * 
 * Scope & Constraints (01-variables-and-io):
 * - Uses strictly sequential execution ( no conditionals or loops).
 * -- Assumes valid integer input in multiples of $5
 */

#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    // Denominations defined as constants to avoid magic numbers
    const int BILL_100 = 100;
    const int BILL_50 = 50;
    const int BILL_20 = 20;
    const int BILL_10 = 10;
    const int BILL_5 = 5;

    // Variables initialized to zero to prevent undefined behavior
    int amount = 0;
    int remainder = 0; 
    int bills100 = 0, bills50 = 0, bills20 = 0, bills10 = 0, bills5 = 0;
    
    // 1. Input
    cout << "\n============================================\n";
    cout << right << setw(36) << "ATM CASH DISPENSER OPTIMIZER"; 
    cout << "\n============================================\n";
    cout <<"\nEnter withdrawal amount (multiples of $5): $";
    cin >> amount; 

    // 2. Greedy Breakdown Calculation
    bills100 = amount / BILL_100;
    remainder = amount % BILL_100;

    bills50 = remainder / BILL_50;
    remainder = remainder % BILL_50;

    bills20 = remainder / BILL_20;
    remainder = remainder % BILL_20;

    bills10 = remainder / BILL_10;
    remainder = remainder % BILL_10;

    bills5 = remainder / BILL_5;
    remainder = remainder % BILL_5; // Should be 0 for valid multiples of $5

    int totalBills = bills100 + bills50 + bills20 + bills10 + bills5;

    
    // 3. Formatted Output
    cout << "\n============================================\n";
    cout << right << setw(31) << "DISPENSING RECEIPT" << endl;
    cout << "--------------------------------------------\n";
    cout << "Requested Amount" << right << setw(17) << ": $" << right << setw(11) << amount << endl;
    cout << "--------------------------------------------\n";
    cout << left << setw(30) << "$100 bills" << ":" << right << setw(13) << bills100 << endl;
    cout << left << setw(30) << "$50 bills" << ":" << right << setw(13) << bills50 << endl;
    cout << left << setw(30) << "$20 bills" << ":" << right << setw(13) << bills20 << endl;
    cout << left << setw(30) << "$10 bills" << ":" << right << setw(13) << bills10 << endl;
    cout << left << setw(30) << "$5 bills" << ":" << right << setw(13) << bills5 << endl;
    cout << "--------------------------------------------\n";
    cout << left << setw(30) << "Total Bills Dispensed" << ":" << right << setw(13) << totalBills << endl;
    cout << left << setw(30) << "Unallocated Remainder" << ": $" << right << setw(11) << remainder << endl;
    cout << "============================================\n";
    

    return 0;
    

}