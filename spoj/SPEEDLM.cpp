#include <bits/stdc++.h>
using namespace std;

// SPEEDLM - Speed Limit
// For each dataset, compute total distance driven

int main() {
    while (true) {
        int n;
        cin >> n;
        if (n == -1) break;
        int prev_time = 0;
        int total_distance = 0;
        for (int i = 0; i < n; ++i) {
            int speed, time;
            cin >> speed >> time;
            total_distance += speed * (time - prev_time);
            prev_time = time;
        }
        cout << total_distance << " miles" << endl;
    }
    return 0;
}
