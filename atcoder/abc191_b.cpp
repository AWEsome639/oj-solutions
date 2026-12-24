#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    int X;
    // Read N and X
    cin >> N >> X;
    vector<int> res;
    // Process each element
    for (int i = 0; i < N; ++i) {
        int a;
        cin >> a;
        if (a != X) {
            res.push_back(a);
        }
    }
    // Output result
    for (size_t i = 0; i < res.size(); ++i) {
        if (i > 0) cout << ' ';
        cout << res[i];
    }
    cout << endl;
    return 0;
}
