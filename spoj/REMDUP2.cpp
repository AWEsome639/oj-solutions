#include <bits/stdc++.h>
using namespace std;

// REMDUP2 - Remove duplicate toffee IDs
// Read N and N integers, print unique IDs in order of first appearance,
// then print them in reverse order.

int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for(int i = 0; i < N; ++i) cin >> A[i];

    set<int> seen;
    vector<int> uniq;
    for(int i = 0; i < N; ++i) {
        if(seen.count(A[i]) == 0) {
            uniq.push_back(A[i]);
            seen.insert(A[i]);
        }
    }

    // Print in order
    for(size_t i = 0; i < uniq.size(); ++i) {
        if(i) cout << ' ';
        cout << uniq[i];
    }
    cout << '\n';

    // Print in reverse order
    for(size_t i = uniq.size(); i-- > 0;) {
        if(i != uniq.size() - 1) cout << ' ';
        cout << uniq[i];
    }
    cout << '\n';

    return 0;
}
