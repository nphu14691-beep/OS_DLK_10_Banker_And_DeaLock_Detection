//  ** Nguyen Tran The Phu **
// System Banker and Deadlock detection
// Full OS Deadlock Analyzer: Manual Input -> Safe Sequence -> Detection -> Recovery
// Test case 5
//           3
//           0 0 0
//           0 1 0
//           2 0 0
//           3 0 3
//           2 1 1
//           0 0 2
//           0 1 0
//           4 0 2
//           3 0 4
//           3 1 1
//           0 0 4
//           0 0 0
//           2 0 2
//           0 0 1
//           1 0 0
//           0 0 2
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>

using namespace std;
// Vector [x y z]
string vecToString(const vector<int>& v) {
    string s = "[";
    for (int i = 0; i < v.size(); i++) {
        s += to_string(v[i]);
        if (i + 1 < v.size()) s += " ";
    }
    s += "]";
    return s;
}
bool fac(vector<bool>& finish_d) {
    for (int i = 0; i < finish_d.size(); i++) {
        if (finish_d[i] == false) return false;
    }
    return true;
}
// Print full system state table
void Print_Full_Table(const vector<int>& applitable, const vector<vector<int>>& application, const vector<vector<int>>& maxMat, const vector<vector<int>>& needMat, const vector<vector<int>>& request) {
    int p = application.size();
    cout << "\n========================= FULL SYSTEM STATE TABLE =========================\n";
    cout << left << setw(10) << "Process"
         << setw(16) << "Allocation"
         << setw(16) << "Max"
         << setw(16) << "Need"
         << setw(16) << "Request"
         << "Available\n";
    cout << "---------------------------------------------------------------------------\n";
    for (int i = 0; i < p; i++) {
        cout << left << setw(10) << ("P" + to_string(i))
             << setw(16) << vecToString(application[i])
             << setw(16) << vecToString(maxMat[i])
             << setw(16) << vecToString(needMat[i])
             << setw(16) << vecToString(request[i]);
        if (i == 0) cout << vecToString(applitable);
        cout << "\n";
    }
    cout << "===========================================================================\n";
}

// Core scanning pass (preserved from your Deadlock_Find logic)
vector<bool> Deadlock_Find(vector<int>& work,
                           const vector<vector<int>>& application,
                           const vector<vector<int>>& targetMat,
                           vector<bool>& finish_d,
                           int& step,
                           vector<int>& sequence) {
    int n1 = work.size();
    int p = application.size();

    for (int i = 0; i < p; i++) {
        if (finish_d[i] == false) {
            int cnt = 0;
            for (int j = 0; j < n1; j++) {
                if (work[j] < targetMat[i][j]) {
                    cnt++;
                }
            }
            cout << "Step " << step++ << " - Check P" << i << ": " << "Target " << vecToString(targetMat[i]) << " <= Work " << vecToString(work);
            if (cnt == 0) {
                for (int j = 0; j < n1; j++) {
                    work[j] += application[i][j];
                }
                finish_d[i] = true;
                sequence.push_back(i);
                cout << " -> OK! Release " << vecToString(application[i]) << " => Work = " << vecToString(work) << "\n";
            } 
            else {
                cout << " -> WAIT\n";
            }
        }
    }
    return finish_d;
}
// Check Safe Sequence (Banker's Algorithm using Need)
void Check_Safe_Sequence(vector<int> applitable, const vector<vector<int>>& application, const vector<vector<int>>& needMat) {
    int p = application.size();
    vector<bool> finish_d(p, false);
    vector<int> safeSeq;
    int step = 1;
    cout << "\n[PHASE 1] CHECKING SAFE SEQUENCE (BANKER'S ALGORITHM - USING 'NEED')\n";
    cout << "Initial Work = " << vecToString(applitable) << "\n";
    cout << "---------------------------------------------------------------------------\n";
    int tt = p;
    while (tt--) {
        vector<bool> prev = finish_d;
        finish_d = Deadlock_Find(applitable, application, needMat, finish_d, step, safeSeq);
        if (fac(finish_d) || prev == finish_d) break;
    }
    cout << "---------------------------------------------------------------------------\n";
    if (fac(finish_d)) {
        cout << "=> RESULT: SYSTEM IS SAFE.\n";
        cout << "=> Safe Sequence: ";
        for (int i = 0; i < safeSeq.size(); i++) {
            cout << "P" << safeSeq[i] << (i + 1 < safeSeq.size() ? " -> " : "\n");
        }
    } 
    else {
        cout << "=> RESULT: SYSTEM IS UNSAFE (No valid Safe Sequence exists).\n";
    }
}

// 2. Deadlock Detection + Step-by-Step Recovery Simulation
void Detect_And_Recover_Deadlock(vector<int> applitable, vector<vector<int>> application, vector<vector<int>> request) {
    int p = application.size();
    int m = applitable.size();
    cout << "\n[PHASE 2] DEADLOCK DETECTION & RECOVERY (USING 'REQUEST')\n";
    vector<bool> terminated(p, false);
    int recoveryRound = 0;
    while (true) {
        vector<int> work = applitable;
        vector<bool> finish_d(p, false);
        vector<int> execOrder;
        int step = 1;

        for (int i = 0; i < p; i++) {
            if (terminated[i]) {
                finish_d[i] = true;
                continue;
            }
            int cnt0 = 0;
            for (int j = 0; j < m; j++) {
                if (application[i][j] == 0) cnt0++;
            }
            if (cnt0 == m) {
                finish_d[i] = true;
                execOrder.push_back(i);
            }
        }
        if (recoveryRound == 0) {
            cout << "--- Initial Detection Pass (Work = " << vecToString(work) << ") ---\n";
        } else {
            cout << "\n--- Re-checking System After Recovery Round " << recoveryRound
                 << " (New Available = " << vecToString(work) << ") ---\n";
        }
        int tt = p;
        while (tt--) {
            vector<bool> prev = finish_d;
            finish_d = Deadlock_Find(work, application, request, finish_d, step, execOrder);
            if (fac(finish_d) || prev == finish_d) break;
        }
        vector<int> deadlocked;
        for (int i = 0; i < p; i++) {
            if (!finish_d[i]) deadlocked.push_back(i);
        }
        if (deadlocked.empty()) {
            cout << "---------------------------------------------------------------------------\n";
            if (recoveryRound == 0) {
                cout << "=> RESULT: NO DEADLOCK DETECTED!\n";
            } else {
                cout << "=> RESULT: DEADLOCK RESOLVED AFTER " << recoveryRound << " RECOVERY STEP(S)!\n";
            }
            cout << "=> Remaining Execution Order: ";
            if (execOrder.empty()) cout << "None (all active processes finished/terminated).\n";
            for (int i = 0; i < execOrder.size(); i++) {
                cout << "P" << execOrder[i] << (i + 1 < execOrder.size() ? " -> " : "\n");
            }
            break;
        }
        recoveryRound++;
        cout << "\n[!] DEADLOCK DETECTED among processes: ";
        for (int i = 0; i < deadlocked.size(); i++) {
            cout << "P" << deadlocked[i] << (i + 1 < deadlocked.size() ? ", " : "\n");
        }
        // Victim selection: Process holding the most total resources
        int victim = deadlocked[0];
        int maxHeld = -1;
        for (int idx : deadlocked) {
            int sumRes = 0;
            for (int j = 0; j < m; j++) sumRes += application[idx][j];
            if (sumRes > maxHeld) {
                maxHeld = sumRes;
                victim = idx;
            }
        }

        cout << "[RECOVERY ACTION #" << recoveryRound << "] Selecting victim process P" << victim
             << " (holds " << maxHeld << " total resource units).\n";
        cout << " -> Terminating P" << victim << " & reclaiming Allocation "
             << vecToString(application[victim]) << " back to Available.\n";

        for (int j = 0; j < m; j++) {
            applitable[j] += application[victim][j];
            application[victim][j] = 0;
            request[victim][j] = 0;
        }
        terminated[victim] = true;
    }
}

int main() {
    int p, m;
    cout << "Enter number of processes (p): ";
    cin >> p;
    cout << "Enter number of resource types (m): ";
    cin >> m;

    vector<int> applitable(m);
    cout << "Enter Available (" << m << " values): ";
    for (int i = 0; i < m; i++) {
        cin >> applitable[i];
    }

    vector<vector<int>> application(p, vector<int>(m));
    cout << "Enter Allocation matrix (" << p << "x" << m << "):\n";
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < m; j++) {
            cin >> application[i][j];
        }
    }
    vector<vector<int>> maxMat(p, vector<int>(m));
    cout << "Enter Max matrix (" << p << "x" << m << "):\n";
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < m; j++) {
            cin >> maxMat[i][j];
        }
    }
    vector<vector<int>> request(p, vector<int>(m));
    cout << "Enter Request matrix (" << p << "x" << m << "):\n";
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < m; j++) {
            cin >> request[i][j];
        }
    }
    // Calculate Need = Max - Allocation and validate
    vector<vector<int>> needMat(p, vector<int>(m));
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < m; j++) {
            needMat[i][j] = maxMat[i][j] - application[i][j];
            if (needMat[i][j] < 0) {
                cout << "\n[ERROR] Invalid input: Allocation exceeds Max at P" << i << "!\n";
                return 0;
            }
        }
    }
    // Run full analysis
    Print_Full_Table(applitable, application, maxMat, needMat, request);
    Check_Safe_Sequence(applitable, application, needMat);
    Detect_And_Recover_Deadlock(applitable, application, request);
    return 0;
}
