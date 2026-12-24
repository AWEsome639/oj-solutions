#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input N and K
    long long N;
    int K;
    cin >> N >> K;

    // Perform the operation K times
    for (int i = 0; i < K; ++i) {
        if (N % 200 == 0) {
            N /= 200;
        } else {
            // Append "200" to the end of N
            string s = to_string(N) + "200";
            N = stoll(s);
        }
    }

    // Output the result
    cout << N << endl;
    return 0;
}
