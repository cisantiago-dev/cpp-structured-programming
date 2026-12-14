// shipping_label.cpp
// Purpose: Generate a formatted shipping label.
// Topic: Variables, string inputs (getline), output formatting.
// Author: Cristian Ivan Santiago | Date: 2026-12-13

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

int main() {

    string senderName;
    string senderCity;
    string receiverName;
    string receiverStreet;
    string receiverCity;
    string receiverZip;
    double packageWeight;
    double shippingCost;

    cout << "\n==================================\n";
    cout << "           SHIPPING LABEL \n"; 
    cout << "----------------------------------\n";

    cout << "Enter your name: ";
    getline(cin, senderName);

    cout << "Enter your City: ";
    getline(cin, senderCity);

    cout << "Enter the receiver's name: ";
    getline(cin, receiverName);

    cout << "Enter the receiver's street address: ";
    getline(cin, receiverStreet);

    cout << "Enter the receiver's City: ";
    getline(cin, receiverCity);

    cout << "Enter the receiver's Zip code: ";
    getline(cin, receiverZip);

    // Ask for package weight (number)
    cout << "Enter the package weight (kg): ";
    cin >> packageWeight;

    // Calculate shipping cost
    shippingCost = packageWeight * 3.50;

    // Print the Final label
    cout << "\n==================================\n";
    cout << "FROM:\n";
    cout << senderName << "\n";
    cout << senderCity << "\n";
    cout << "----------------------------------\n";
    cout << "TO:\n";
    cout << receiverName << "\n";
    cout << receiverStreet << "\n";
    cout << receiverCity <<", ZIP: " << receiverZip << "\n"; // Here we combine city and ZIP
    cout << "----------------------------------\n";

    // Print weight and cost with alignment (using setw)
    cout << left << setw(15) << "Package Weight" << ": " << fixed << setprecision(1) << packageWeight << " kg\n";
    cout << left << setw(15) << "Total Cost" << ": $ " << fixed << setprecision(2) << shippingCost << "\n";
    cout << "==================================\n";

    return 0;
}