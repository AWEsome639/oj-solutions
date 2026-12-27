#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    cin >> T;
    for (int i = 1; i <= T; ++i) {
        int N;
        cin >> N;
        int start = 9 * 60; // 09:00 in minutes from midnight
        int total = (start + N) % 1440; // wrap around 24 hours
        int hh = total / 60;
        int mm = total % 60;
        printf("Scenario #%d: %02d:%02d\n", i, hh, mm);
    }
    return 0;
}
