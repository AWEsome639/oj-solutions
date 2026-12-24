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
    int pos = 0;
    // Move to the right as long as the next platform is higher
    while (pos + 1 < N && H[pos + 1] > H[pos]) {
        ++pos;
    }
    cout << H[pos] << endl;
    return 0;
}
