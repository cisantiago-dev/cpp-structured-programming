/**
 * @file split_bill_tip_tax.cpp
 * @brief Calculates tax, tip, total, and per-person split for shared dining bills.
 *
 * Problem: Menu prices in the US exclude sales tax and gratuity. Manually
 * splitting bills among groups often leads to miscalculations, such as
 * accidentally tipping on top of sales tax.
 * Solution: Computes sales tax and tip independently from the pre-tax subtotal,
 * aggregates the final balance, and divides it evenly per diner using strict
 * two-decimal currency formatting.
 *
 * Scope & Constraints (01-variables-and-io):
 * - Strictly sequential execution (no conditionals or loops).
 * - Assumes positive numeric inputs and at least 1 diner.
 */

#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    // Constant to avoid magic numbers during percentage-to-decimal conversion
    const double PERCENT_DIVISOR = 100.0;

    // Input variables initialized to prevent undefined behavior
    double subtotal  = 0.0;
    double taxRate   = 0.0;
    double tipRate   = 0.0;
    int    partySize = 1;

    // 1. Input
    cout << "\n============================================\n";
    cout << right << setw(36) << "RESTAURANT BILL & TIP SPLITTER" << endl;
    cout << "============================================\n";

    cout << "\nEnter pre-tax subtotal ($): $";
    cin >> subtotal;

    cout << "Enter local sales tax rate (e.g., 9.375): ";
    cin >> taxRate;

    cout << "Enter desired tip percentage (e.g., 18): ";
    cin >> tipRate;

    cout << "Enter number of people splitting the bill: ";
    cin >> partySize;

    // 2. Financial Calculations
    // Both tax and tip are calculated strictly on the pre-tax subtotal
    double taxAmount     = subtotal * (taxRate / PERCENT_DIVISOR);
    double tipAmount     = subtotal * (tipRate / PERCENT_DIVISOR);
    double grandTotal    = subtotal + taxAmount + tipAmount;
    double costPerPerson = grandTotal / partySize;

    // 3. Formatted Monetary Output
    cout << fixed << setprecision(2);

    cout << "\n============================================\n";
    cout << right << setw(29) << "BILL BREAKDOWN" << endl;
    cout << "--------------------------------------------\n";
    cout << left << setw(28) << "Pre-tax Subtotal" << ": $" << right << setw(13) << subtotal      << endl;
    cout << left << setw(28) << "Sales Tax"        << ": $" << right << setw(13) << taxAmount     << endl;
    cout << left << setw(28) << "Gratuity (Tip)"   << ": $" << right << setw(13) << tipAmount     << endl;
    cout << "--------------------------------------------\n";
    cout << left << setw(28) << "Grand Total"      << ": $" << right << setw(13) << grandTotal    << endl;
    cout << left << setw(28) << "Cost Per Person"  << ": $" << right << setw(13) << costPerPerson << endl;
    cout << "============================================\n";
    cout << endl;

    return 0;
}
