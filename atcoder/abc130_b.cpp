#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, X;
    cin >> N >> X;
    vector<int> L(N);
    for (int i = 0; i < N; ++i) {
        cin >> L[i];
    }
    int count = 0;
    int pos = 0;
    // The ball starts at position 0 (first bounce)
    count++; // D_1 = 0 is always counted
    for (int i = 0; i < N; ++i) {
        pos += L[i];
        if (pos <= X) {
            count++;
        }
    }
    cout << count << endl;
    return 0;
}
