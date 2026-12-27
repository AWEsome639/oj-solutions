#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int T;
    cin >> T;
    for(int case_num = 1; case_num <= T; ++case_num) {
        long long N;
        cin >> N;
        long long matches = 3 * N * (N + 1) / 2;
        cout << "Case #" << case_num << ": " << matches << endl;
    }
    return 0;
}
