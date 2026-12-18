/**
 * @file order_book_circuit_breaker.cpp
 * @brief Simulates an automated stock exchange Circuit Breaker (LULD / Market Halt).
 *
 * Problem: Algorithmic trading loops can trigger flash crashes, wiping out
 * market liquidity in seconds before human operators can intervene.
 * Solution: Monitors real-time price ticks against the session opening price,
 * calculating drawdown percentages and enforcing tiered trading halts
 * (Level 1: 7%, Level 2: 13%, Level 3: 20% full session shutdown).
 *
 * Scope & Constraints (02-conditionals-and-loops):
 * - Uses while loops, boolean state flags, and multi-branch if/else logic.
 * - Assumes valid positive price inputs (or -1 to close the session).
 */

#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    // Regulatory drawdown thresholds (US Equity Market Circuit Breaker standards)
    const double LEVEL_1_DROP_THRESHOLD = 0.07; // 7% drop triggers Level 1 halt
    const double LEVEL_2_DROP_THRESHOLD = 0.13; // 13% drop triggers Level 2 halt
    const double LEVEL_3_DROP_THRESHOLD = 0.20; // 20% drop triggers full day halt
    const double CLOSE_SESSION_SIGNAL   = -1.0;

    // Market state variables initialized defensively
    double openPrice      = 0.0;
    double currentPrice   = 0.0;
    int    ticksProcessed = 0;
    int    haltCount      = 0;
    bool   isMarketOpen   = true;

        // 1. Market Open Setup
    cout << "\n====================================================\n";
    cout << right << setw(42) << "EXCHANGE ORDER BOOK: CIRCUIT BREAKER" << endl;
    cout << "====================================================\n";
    cout << "Enter session opening price ($): $";
    cin >> openPrice;

    cout << "\nMonitoring live price ticks (enter " << CLOSE_SESSION_SIGNAL << " to close):\n\n";

    // 2. Real-Time Tick Monitoring Loop
    // Runs while market is active and user has not sent the close signal
    while (isMarketOpen) {
        cout << "Incoming tick price ($): $";
        cin >> currentPrice;

        if (currentPrice == CLOSE_SESSION_SIGNAL) {
            cout << "  [INFO] Regular market close signal received.\n\n";
            break;
        }

        if (currentPrice <= 0.0) {
            cout << "  [WARN] Invalid tick price. Must be greater than $0.00.\n\n";
            continue;
        }

        ticksProcessed++;

        // Calculate percentage drop from opening price (positive value = loss)
        double dropRatio = (openPrice - currentPrice) / openPrice;

        // Evaluate circuit breaker tiers from highest severity to lowest
        if (dropRatio >= LEVEL_3_DROP_THRESHOLD) {
            haltCount++;
            isMarketOpen = false; // Shuts down the loop cleanly on next check
            cout << fixed << setprecision(2);
            cout << "  [CRITICAL - LEVEL 3 HALT] Drawdown of " << (dropRatio * 100.0)
                 << "% breached 20% limit. Market CLOSED for the day!\n\n";
        } else if (dropRatio >= LEVEL_2_DROP_THRESHOLD) {
            haltCount++;
            cout << fixed << setprecision(2);
            cout << "  [ALERT - LEVEL 2 HALT] Drawdown of " << (dropRatio * 100.0)
                 << "% breached 13% limit. Trading paused for 15 minutes.\n\n";
        } else if (dropRatio >= LEVEL_1_DROP_THRESHOLD) {
            haltCount++;
            cout << fixed << setprecision(2);
            cout << "  [WARNING - LEVEL 1 HALT] Drawdown of " << (dropRatio * 100.0)
                 << "% breached 7% limit. Trading paused for 15 minutes.\n\n";
        } else {
            cout << fixed << setprecision(2);
            cout << "  [ACTIVE] Price $" << currentPrice << " within normal volatility bounds.\n\n";
        }
    }

        // 3. End-of-Day Audit Summary (52-character uniform width)
    cout << fixed << setprecision(2);
    cout << "====================================================\n";
    cout << right << setw(38) << "END-OF-DAY MARKET AUDIT" << endl;
    cout << "----------------------------------------------------\n";
    cout << left << setw(34) << "Session Opening Price"   << ": $" << right << setw(15) << openPrice      << endl;
    cout << left << setw(34) << "Total Ticks Processed"   << ":  " << right << setw(15) << ticksProcessed << endl;
    cout << left << setw(34) << "Circuit Breaker Halts"   << ":  " << right << setw(15) << haltCount      << endl;
    cout << left << setw(34) << "Session Close Status"    << ":  " << right << setw(15)
         << (isMarketOpen ? "NORMAL CLOSE" : "HALTED (LVL 3)") << endl;
    cout << "====================================================\n\n";

    return 0;
}

