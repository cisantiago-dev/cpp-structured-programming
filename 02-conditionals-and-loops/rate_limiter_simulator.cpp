/**
 * @file rate_limiter_simulator.cpp
 * @brief Simulates a Fixed-Window API Rate Limiter for DDoS and abuse mitigation.
 *
 * Problem: High-traffic backend services are vulnerable to request flooding
 * (DDoS or scraping), which exhausts CPU/memory and degrades service for
 * legitimate users.
 * Solution: Implements a Fixed-Window Rate Limiter that tracks incoming
 * request timestamps, resets counters per time window, and enforces a strict
 * request quota using standard HTTP status codes (200 OK vs. 429 Too Many Requests).
 *
 * Scope & Constraints (02-conditionals-and-loops):
 * - Uses while loops, conditional branching (if/else), and logical operators.
 * - Assumes timestamps are entered in non-decreasing chronological order.
 */

 #include <iomanip>
 #include <iostream>
 using namespace std;

 int main() {
    // / Server configuration constants (Fixed Window: max 5 requests per 10 seconds)
    const int MAX_REQUESTS_PER_WINDOW = 5; 
    const int WINDOW_DURATION_SEC     = 10;
    const int EXIT_SIGNAL             = -1;

    // Telemetry and state variables
    int currentTimestamp = 0;
    int windowStartTime  = 0;
    int requestsInWindow = 0;
    int totalAccepted    = 0;
    int totalBlocked     = 0;

    // 1. Server Initialization Banner
    cout << "\n====================================================\n";
    cout << " API GATEWAY: FIXED-WINDOW RATE LIMITER" << endl;
    cout << "====================================================\n";
    cout << "Policy: Max " << MAX_REQUESTS_PER_WINDOW << " requests every " << WINDOW_DURATION_SEC << " seconds\n";
    cout << "Enter request timestamp in seconds (" << EXIT_SIGNAL << " to stop)\n\n"; 
    
    // 2. Main Server Event Loop
    while (true) {
        cout <<"Incoming request at second: ";
        cin >> currentTimestamp;

        // Check for server shutdown signal
        if(currentTimestamp == EXIT_SIGNAL) {
            break;
        }

        // validate chronological order (prevent time-travel input bugs)
        if(currentTimestamp < windowStartTime) {
            cout << " [WARN] Invalid timestamp. Time cannot move backwards\n\n";
            continue;
        }

        // Check if the current time window has expired: if so, reset window
        if(currentTimestamp - windowStartTime >= WINDOW_DURATION_SEC) {
            windowStartTime = currentTimestamp;
            requestsInWindow = 0;
            cout << "  [INFO] New time window started at t = " << windowStartTime <<  "s\n";
        }

        // Enforce rate limit policy
        if(requestsInWindow < MAX_REQUESTS_PER_WINDOW) {
            requestsInWindow++;
            totalAccepted++;
            cout << "  [200 OK] Request allowed (" << requestsInWindow << "/"  << MAX_REQUESTS_PER_WINDOW << " in window)\n\n";
        } else { 
            totalBlocked++;
            cout << "  [429 BLOCKED] Rate Limit exceeded! Try again after T = " << (windowStartTime + WINDOW_DURATION_SEC) << "s\n\n";
        }
    }

    // Server Shutdow Telemetry Report
    int totalRequests = totalAccepted + totalBlocked;
    double blockRate  = (totalRequests > 0)
                        ? (static_cast<double>(totalBlocked) / totalRequests) * 100.0
                        : 0.0;

    cout << fixed << setprecision(2);
    cout << "\n====================================================\n";
    cout << right << setw(39) << "TRAFFIC TELEMETRY SUMMARY" << endl;
    cout << "----------------------------------------------------\n";
    cout << left << setw(34) << "Total Incoming Requests" << ":  " << right << setw(15) << totalRequests << endl;
    cout << left << setw(34) << "Accepted Requests (200 OK)" << ":  " << right << setw(15) << totalAccepted << endl;
    cout << left << setw(34) << "Blocked Requests (429 DDoS)" << ":  " << right << setw(15) << totalBlocked  << endl;
    cout << left << setw(34) << "Mitigation Block Rate" << ": %" << right << setw(15) << blockRate     << endl;
    cout << "====================================================\n\n";

    return 0;


}