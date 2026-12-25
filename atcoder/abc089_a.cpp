#include <bits/stdc++.h>
using namespace std;

// This function calculates the maximum number of groups
// with at least 3 students that can be formed from N students.
int main() {
    int N;
    cin >> N;
    // Each group must have at least 3 students.
    // The maximum number of such groups is N / 3.
    cout << N / 3 << endl;
    return 0;
}
