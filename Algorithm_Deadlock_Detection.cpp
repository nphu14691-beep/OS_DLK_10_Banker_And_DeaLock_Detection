//  ** The Phu **
// Martrix - Deadlock detection
// Kiểm tra bế tắc các tiến trình
// Xem nó có hai hoặc nhiều tiến trình nào dùng chung tài nguyên của nhau dẫn đến bị đứng vĩnh viễn không
// test case 
// 5
// 3
// 0 0 0
// 0 1 0
// 2 0 0
// 3 0 3
// 2 1 1
// 0 0 2
// 0 0 0
// 2 0 2
// 0 0 1
// 1 0 0
// 0 0 2

#include <iostream>
#include <algorithm>
#include <vector>
#include <cmath>
#include <climits>

using namespace std;

bool fac(vector<bool>& finish_d){
    for(int i = 0; i < finish_d.size(); i++){
        if(finish_d[i] == false){
            return false;
        }
    }
    return true;
}

// Cài đặt thuật toán
vector<bool> Deadlock_Find(vector<int>& applitable, vector<vector<int>>& application, vector<vector<int>>& request, vector<bool>& finish_d){
    int n1 = applitable.size(); // Chiều dài của tài nguyên
    int p = application.size();
    int n4 = finish_d.size(); // Chiều dài tìm kiếm ans
    int deadlock = 0;
    
    for(int i = 0; i < p; i++){
        if(finish_d[i] == false){
            int cnt = 0;
            for(int j = 0; j < n1; j++){
                if(applitable[j] < request[i][j]){
                    cnt++;
                }
            }
            if(cnt == 0){
                for(int j = 0; j < n1; j++){
                    applitable[j] = applitable[j] + application[i][j];
                }
                finish_d[i] = true;
            }
        }
    }
    return finish_d;
}

int main(){
    // khai báo tiến trình 
    int p;
    cin >> p;
    // Khai báo tài nguyên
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
    
    // Khia báo Finish kiểm tra xem có tến Trình nào bị kẹt hay không
    // 0 là bị bế tác, còn 1 là ổn tốt
    vector<bool> finish_d(p, false);
    for(int i = 0; i < p; i++){
        int cnt0 = 0;
        for(int j = 0; j < m; j++){
            if(application[i][j] == 0) cnt0++;
        }
        if(cnt0 == m) finish_d[i] = true;
    }

    int tt = p;
    while(tt--){
        finish_d = Deadlock_Find(applitable, application, request, finish_d);
        if(fac(finish_d)){
            break;
        }
    }
    
    vector <int> ansDlock;
    for(int i = 0; i < p; i++){
        if(finish_d[i] == false){
            ansDlock.push_back(i);
        }
    }
    if(ansDlock.size() > 0){
        cout << "Hệ Thống bị Lỗi" << endl;
        for(int i = 0; i < ansDlock.size(); i++){
            cout << "Deadlock ở tiến trình thứ " << ansDlock[i] << endl;
        }
    }
    else{
        cout << "Hệ Thống an toàn" << endl;
    }
    return 0;
}
