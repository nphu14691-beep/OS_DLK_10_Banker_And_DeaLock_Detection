#include <iostream>
#include <vector>
#include <iomanip>
#include <stdexcept>
#include <string>

using namespace std;

struct BankerState {
    int n{}; // So tien trinh
    int m{}; // So loai tai nguyen
    vector<int> total;              // Tong tai nguyen he thong (m)
    vector<int> available;          // Tai nguyen hien co (m)
    vector<vector<int>> allocation; // Da lay / bi giu (n x m)
    vector<vector<int>> max_need;   // Toi da (n x m)
    vector<vector<int>> need;       // Nhu cau con lai de hoan thanh (n x m)
};

vector<int> totalAllocated(const BankerState& s) {
    vector<int> sum(s.m, 0);
    for (int i = 0; i < s.n; ++i) {
        for (int j = 0; j < s.m; ++j) {
            sum[j] += s.allocation[i][j];
        }
    }
    return sum;
}

void validateTotals(const BankerState& s) {
    vector<int> alloc_sum = totalAllocated(s);
    for (int j = 0; j < s.m; ++j) {
        if (s.available[j] < 0) {
            throw invalid_argument("Available am tai R" + to_string(j));
        }
        long long lhs = static_cast<long long>(alloc_sum[j]) + s.available[j];
        long long rhs = s.total[j];
        if (lhs != rhs) {
            throw invalid_argument(
                "Lech tong tai nguyen tai R" + to_string(j) +
                ": sum(Allocation) + Available = " + to_string(lhs) +
                " != Total = " + to_string(rhs)
            );
        }
    }
}

void printMatrix(const string& title, const vector<vector<int>>& mat) {
    cout << "\n--- " << title << " ---\n";
    for (size_t i = 0; i < mat.size(); ++i) {
        cout << "P" << i << ": ";
        for (int v : mat[i]) {
            cout << setw(4) << v;
        }
        cout << '\n';
    }
}

BankerState readInput(bool auto_compute_need = true) {
    BankerState s;
    if (!(cin >> s.n >> s.m) || s.n <= 0 || s.m <= 0) {
        throw invalid_argument("So tien trinh va so loai tai nguyen phai > 0.");
    }

    s.total.assign(s.m, 0);
    s.available.assign(s.m, 0);
    s.allocation.assign(s.n, vector<int>(s.m, 0));
    s.max_need.assign(s.n, vector<int>(s.m, 0));
    s.need.assign(s.n, vector<int>(s.m, 0));

    for (int j = 0; j < s.m; ++j) {
        cin >> s.total[j];
    }

    for (int j = 0; j < s.m; ++j) {
        cin >> s.available[j];
    }


    for (int i = 0; i < s.n; ++i) {
        for (int j = 0; j < s.m; ++j) {
            cin >> s.allocation[i][j];
            if (s.allocation[i][j] < 0) {
                throw invalid_argument("Allocation am tai P" + to_string(i) + ", R" + to_string(j));
            }
        }
    }

    for (int i = 0; i < s.n; ++i) {
        for (int j = 0; j < s.m; ++j) {
            cin >> s.max_need[i][j];
            if (s.max_need[i][j] < s.allocation[i][j]) {
                throw invalid_argument("Max < Allocation tai P" + to_string(i) + ", R" + to_string(j));
            }
        }
    }

    if (auto_compute_need) {
        for (int i = 0; i < s.n; ++i) {
            for (int j = 0; j < s.m; ++j) {
                s.need[i][j] = s.max_need[i][j] - s.allocation[i][j];
            }
        }
    } else {
        for (int i = 0; i < s.n; ++i) {
            for (int j = 0; j < s.m; ++j) {
                cin >> s.need[i][j];
            }
        }
    }

    validateTotals(s);
    return s;
}

bool isSafe(const BankerState& s, vector<int>& safe_seq) {
    vector<int> work = s.available;
    vector<bool> finish(s.n, false);
    safe_seq.clear();
    safe_seq.reserve(s.n);

    while (static_cast<int>(safe_seq.size()) < s.n) {
        bool progressed = false;
        for (int i = 0; i < s.n; ++i) {
            if (finish[i]) continue;

            bool can_run = true;
            for (int j = 0; j < s.m; ++j) {
                if (s.need[i][j] > work[j]) {
                    can_run = false;
                    break;
                }
            }

            if (can_run) {
                for (int j = 0; j < s.m; ++j) {
                    work[j] += s.allocation[i][j];
                }
                finish[i] = true;
                safe_seq.push_back(i);
                progressed = true;
            }
        }
        if (!progressed) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    try {
        BankerState state = readInput(true);

        vector<int> alloc_sum = totalAllocated(state);

        printMatrix("Allocation (Bi giu)", state.allocation);
        printMatrix("Max (Toi da)", state.max_need);
        printMatrix("Need (Can de hoan thanh)", state.need);

        cout << "\n--- Total (Tong he thong) ---\n";
        for (int v : state.total) cout << setw(4) << v;
        cout << "\n--- sum(Allocation) ---\n";
        for (int v : alloc_sum) cout << setw(4) << v;
        cout << "\n--- Available (Hien co) ---\n";
        for (int v : state.available) cout << setw(4) << v;
        cout << "\nKiem tra tong hop le: sum(Allocation) + Available == Total (OK)\n";

        vector<int> safe_seq;
        if (isSafe(state, safe_seq)) {
            cout << "\nTrang thai AN TOAN. Chuoi an toan: ";
            for (size_t i = 0; i < safe_seq.size(); ++i) {
                cout << "P" << safe_seq[i] << (i + 1 < safe_seq.size() ? " -> " : "\n");
            }
        } else {
            cout << "\nTrang thai KHONG AN TOAN (nguy co deadlock).\n";
        }
    } catch (const exception& ex) {
        cerr << "Loi input: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}