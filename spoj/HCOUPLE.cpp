#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    cin >> T;
    for (int case_num = 1; case_num <= T; ++case_num) {
        string name;
        cin >> name;
        int sum = 0;
        for (char c : name) {
            sum += (int)c;
        }
        cout << "Case " << case_num << ": " << (sum % 3 == 0 ? "Yes" : "No") << endl;
    }
    return 0;
}
