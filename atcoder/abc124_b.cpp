#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> H(N);
    for (int i = 0; i < N; ++i) {
        cin >> H[i];
    }

    int count = 0;
    int max_height = 0;
    for (int i = 0; i < N; ++i) {
        // If current mountain is not lower than all previous ones
        if (i == 0 || H[i] >= max_height) {
            ++count;
        }
        if (H[i] > max_height) {
            max_height = H[i];
        }
    }
    cout << count << endl;
    return 0;
}
