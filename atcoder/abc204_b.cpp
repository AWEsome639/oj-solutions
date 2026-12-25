#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    int total = 0;
    for (int i = 0; i < N; ++i) {
        int A;
        cin >> A;
        // If the tree has more than 10 nuts, take (A - 10) nuts
        if (A > 10) {
            total += (A - 10);
        }
        // Otherwise, take 0 nuts (do nothing)
    }
    cout << total << endl;
    return 0;
}
