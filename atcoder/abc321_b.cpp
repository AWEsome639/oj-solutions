#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, X;
    cin >> N >> X;
    vector<int> A(N-1);
    for(int i=0; i<N-1; ++i) cin >> A[i];

    int answer = -1;
    // Try all possible scores for the last round
    for(int s=0; s<=100; ++s) {
        vector<int> scores = A;
        scores.push_back(s);
        sort(scores.begin(), scores.end());
        int sum = 0;
        // Sum from the 2nd to (N-1)th element (1-based)
        for(int i=1; i<N-1; ++i) {
            sum += scores[i];
        }
        if(sum >= X) {
            answer = s;
            break;
        }
    }
    cout << answer << endl;
    return 0;
}
