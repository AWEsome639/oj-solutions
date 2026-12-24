#include <bits/stdc++.h>
using namespace std;

// Count the number of different integers in the sequence
int main() {
    int N;
    cin >> N;
    set<int> s; // Use set to store unique integers
    for (int i = 0; i < N; ++i) {
        int x;
        cin >> x;
        s.insert(x);
    }
    cout << s.size() << endl;
    return 0;
}
