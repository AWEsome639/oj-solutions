#include <bits/stdc++.h>
using namespace std;

// Function to calculate the maximum probability
double maxProbability(int N) {
    // If there is only one box, the probability is 0.5
    if (N == 1) return 0.5;

    // The optimal strategy is to place one white ball in one box
    // and all the remaining white and black balls in the other boxes.
    // This maximizes the probability of picking a white ball.
    return (double)N / (double)(N + 1);
}

int main() {
    int T;
    cin >> T;
    vector<int> testCases(T);

    // Read all test cases
    for (int i = 0; i < T; ++i) {
        cin >> testCases[i];
    }

    // Process each test case and output the result
    for (int i = 0; i < T; ++i) {
        cout << fixed << setprecision(8) << maxProbability(testCases[i]) << endl;
    }

    return 0;
}
