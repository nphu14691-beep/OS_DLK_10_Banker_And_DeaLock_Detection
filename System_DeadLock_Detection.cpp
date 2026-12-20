//  ** The Phu **
// Algorithm find deadlock
// Matrix - Deadlock detection
#include <iostream>
#include <algorithm>
#include <vector>
#include <cmath>
#include <climits>
#include <iomanip>
#include <string>

using namespace std;
// Helper function to format vector as [x y z]
string vecToString(const vector<int>& v) {
    string s = "[";
    for (int i = 0; i < v.size(); i++) {
        s += to_string(v[i]);
        if (i + 1 < v.size()) s += " ";
    }
    s += "]";
    return s;
}
// Print initial matrices table 
void Print_Table(vector<int>& applitable, vector<vector<int>>& application, vector<vector<int>>& request) {
    int p = application.size();
    cout << "\n==================== SYSTEM STATE TABLE ====================\n";
    cout << left << setw(12) << "Process"
         << setw(20) << "Allocation"
         << setw(20) << "Request"
         << "Available\n";
    cout << "------------------------------------------------------------\n";
    for (int i = 0; i < p; i++) {
        cout << left << setw(12) << ("P" + to_string(i))
             << setw(20) << vecToString(application[i])
             << setw(20) << vecToString(request[i]);
        if (i == 0) {
            cout << vecToString(applitable);
        }
        cout << "\n";
    }
    cout << "============================================================\n";
}
bool fac(vector<bool>& finish_d){
    for(int i = 0; i < finish_d.size(); i++){
        if(finish_d[i] == false){
            return false;
        }
    }
    return true;
}
// Algorithm 
vector<bool> Deadlock_Find(vector<int>& applitable, vector<vector<int>>& application, vector<vector<int>>& request, vector<bool>& finish_d, int& step){
    int n1 = applitable.size();
    int p = application.size();
    
    for(int i = 0; i < p; i++){
        if(finish_d[i] == false){
            int cnt = 0;
            for(int j = 0; j < n1; j++){
                if(applitable[j] < request[i][j]){
                    cnt++;
                }
            }
            
            cout << "Step " << step++ << " - Check P" << i << ": "
                 << "Request " << vecToString(request[i]) 
                 << " <= Work " << vecToString(applitable);

            if(cnt == 0){
                cout << "  -> SATISFIED!\n";
                for(int j = 0; j < n1; j++){
                    applitable[j] = applitable[j] + application[i][j];
                }
                finish_d[i] = true;
                cout << "         P" << i << " finishes & releases " << vecToString(application[i]) 
                     << " -> New Work = " << vecToString(applitable) << "\n";
            } else {
                cout << "  -> WAIT (Insufficient resources)\n";
            }
        }
    }
    return finish_d;
}

int main(){
    int p;
    cin >> p;
    int m;
    cin >> m;
    
    vector <int> applitable(m);
    for(int i = 0; i < m; i++){
        cin >> applitable[i];
    }
    
    vector <vector<int>> application;
    for(int i = 0; i < p; i++){
        vector<int> app(m);
        for(int j = 0; j < m; j++){
            cin >> app[j];
        }
        application.push_back(app);
    }
    
    vector<vector<int>> request;
    for(int i = 0; i < p; i++){
        vector<int> req(m);
        for(int j = 0; j < m; j++){
            cin >> req[j];
        }
        request.push_back(req);
    }
    // Print initial matrix table
    Print_Table(applitable, application, request);
    
    vector<bool> finish_d(p, false);
    cout << "\n================= STEP-BY-STEP SIMULATION ==================\n";
    cout << "Initial Work = " << vecToString(applitable) << "\n";

    for(int i = 0; i < p; i++){
        int cnt0 = 0;
        for(int j = 0; j < m; j++){
            if(application[i][j] == 0) cnt0++;
        }
        if(cnt0 == m) {
            finish_d[i] = true;
            cout << "  -> P" << i << " holds no resources (Allocation = 0) -> Finish[" << i << "] = true\n";
        }
    }
    cout << "------------------------------------------------------------\n";
    int tt = p;
    int step = 1;
    while(tt--){
        vector<bool> prev_finish = finish_d;
        finish_d = Deadlock_Find(applitable, application, request, finish_d, step);     
        // Stop early if all processes finished or no progress was made in this pass
        if(fac(finish_d) || prev_finish == finish_d){
            break;
        }
    }
    cout << "============================================================\n";
    vector <int> ansDlock;
    for(int i = 0; i < p; i++){
        if(finish_d[i] == false){
            ansDlock.push_back(i);
        }
    }
    cout << "\nCONCLUSION: ";
    if(ansDlock.empty()){
        cout << "No deadlock detected. The system is SAFE.\n";
    } else {
        cout << "Deadlock detected at processes: ";
        for(int i = 0; i < ansDlock.size(); i++){
            cout << "P" << ansDlock[i] << (i + 1 < ansDlock.size() ? ", " : "\n");
        }
    }
    return 0;
}
