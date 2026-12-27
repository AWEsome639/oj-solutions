#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int s[3], a[3];
    int team_num = 1;
    // read until EOF
    while (cin >> s[0] >> s[1] >> s[2] >> a[0] >> a[1] >> a[2]) {
        int solved = 0;
        long long total_time = 0;
        for (int i = 0; i < 3; ++i) {
            if (s[i] > 0) {
                ++solved;
                total_time += s[i] + 20 * 60 * (a[i] - 1);
            }
        }
        cout << "team " << team_num << ": " << solved << ", " << total_time << endl;
        ++team_num;
    }
    return 0;
}
