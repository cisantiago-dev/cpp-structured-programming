/**
 * @file credit_card_payoff_estimator.cpp
 * @brief Estimates months to pay off credit card debt and total interest cost.
 * 
 * Problem: High APR revolving debt compounds monthly, making it difficult for 
 * consumers to estimate how long fixed monthly payments will take to clear a balance and how much total interest will accrue.
 * Solution: Uses logarithmic amortization formulas from <cmath> to compute the exact payoff horizon in months, total amount paid, and total interest cost
 * 
 * Scope & Constraints (01-variables-and-io);
 * -Strictly sequential execution (no conditionals or loops).
 * - Assumes monthly payment exceeds the first month's accrued interest
 * (otherwise the logarithmic argument becomes <=0, resulting in NaN).
 */

#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    // Financial constants to eliminate magic numbers
    const double PERCENT_DIVISOR = 100.0;
    const double MONTHS_PER_YEAR = 12.0;

    // Input variables initialized to zero
    double balance        = 0.0;
    double apr            = 0.0;
    double monthlyPayment = 0.0;

    // 1. Input
    cout <<"\n============================================\n";
    cout << right << setw(36) << "CREDIT CARD PAYOFF ESTIMATOR" << endl;
    cout <<"============================================\n";

    cout << endl;
    cout <<"Enter current card balance ($): $";
    cin >> balance;

    cout <<"Enter Annual Percentage Rate (APR %): ";
    cin >> apr;

    cout <<"Enter fixed monthly payment ($): $";
    cin >> monthlyPayment;

    // 2. Amortization Calculations
    // Convert annual percentage rate to monthly decimal rate
    double monthlyRate = (apr/ PERCENT_DIVISOR) / MONTHS_PER_YEAR;

    // Calculate exact months using natural logarithm: -ln(1 - (B * r) / P) / ln(1 + r)
    double exactMonths = -log(1.0 - (balance * monthlyRate) / monthlyPayment) / log(1 + monthlyRate);

    // Round up to the nearest whole month using std::ceil
    int totalMonths = static_cast<int>(ceil(exactMonths));

    // Total outlay and interest metrics (using exactMonths for accurate total cash flow)
    double totalPaid     = exactMonths * monthlyPayment;
    double totalInterest = totalPaid - balance;

    // 3. Formatted output
    cout << fixed << setprecision(2);

    cout <<"\n============================================\n";
    cout << right << setw(31) << "AMORTIZATION SUMMARY" << endl;
    cout <<"--------------------------------------------\n";
    cout << left << setw(28) << "Initial Balance" << ": $" << right << setw(13) << balance << endl;
    cout << left << setw(28) << "Monthly Payment" << ": $" << right << setw(13) << monthlyPayment << endl;
    cout <<"--------------------------------------------\n";
    cout << left << setw(28) << "Payoff Time (Months)" << ": " << right << setw(13) << totalMonths << endl;
    cout << left << setw(28) << "Total Interest Paid" << ": $" << right << setw(13) << totalInterest << endl;
    cout << left << setw(28) << "Total Amount Paid" << ": $" << right << setw(13) << totalPaid << endl;
    cout <<"============================================\n";
    cout << endl;

    return 0;

}
