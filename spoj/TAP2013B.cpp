#include <bits/stdc++.h>
using namespace std;

// presidential election first round

int main() {
    int N;
    cin >> N;
    vector<int> V(N);
    int total = 0;
    for (int i = 0; i < N; ++i) {
        cin >> V[i];
        total += V[i];
    }
    // Find max and second max
    int mx = -1, other2 = -1;
    for (int i = 0; i < N; ++i) {
        if (V[i] > mx) {
            other2 = mx;
            mx = V[i];
        } else if (V[i] > other2) {
            other2 = V[i];
        }
    }
    // Check if mx is strictly more than every other
    bool unique_max = true;
    for (int i = 0; i < N; ++i) {
        if (V[i] != mx && V[i] >= mx) unique_max = false;
    }
    if (!unique_max) {
        cout << 2 << endl;
        return 0;
    }
    // Check win conditions
    if (mx * 100 >= 45 * total) {
        cout << 1 << endl;
    } else if (mx * 100 >= 40 * total && (mx - other2) * 100 >= 10 * total) {
        cout << 1 << endl;
    } else {
        cout << 2 << endl;
    }
    return 0;
}
