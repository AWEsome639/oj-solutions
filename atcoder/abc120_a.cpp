#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B, C;
    cin >> A >> B >> C;
    // Calculate the maximum number of times he can hear the sound
    int max_times = B / A;
    // The answer is the minimum of max_times and C
    cout << min(max_times, C) << endl;
    return 0;
}
