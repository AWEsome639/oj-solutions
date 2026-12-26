#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, A;
    cin >> N >> A;
    vector<int> T(N);
    for (int i = 0; i < N; ++i) {
        cin >> T[i];
    }
    // Time when the booth becomes free
    int booth_free_time = 0;
    for (int i = 0; i < N; ++i) {
        // The person can start when they arrive or when the booth is free, whichever is later
        int start_time = max(T[i], booth_free_time);
        int finish_time = start_time + A;
        cout << finish_time << endl;
        booth_free_time = finish_time;
    }
    return 0;
}
