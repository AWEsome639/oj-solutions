#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input values
    int A, B, C, K;
    cin >> A >> B >> C >> K;

    // Store the numbers in a vector
    vector<int> nums = {A, B, C};

    // Perform K operations
    for (int i = 0; i < K; ++i) {
        // Find the index of the largest number
        int idx = 0;
        if (nums[1] > nums[idx]) idx = 1;
        if (nums[2] > nums[idx]) idx = 2;
        // Double the largest number
        nums[idx] *= 2;
    }

    // Calculate the sum
    int sum = nums[0] + nums[1] + nums[2];

    // Output the result
    cout << sum << endl;

    return 0;
}
