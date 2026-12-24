#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    int num;
    // For N >= 42, skip AGC042 (i.e., add 1)
    if (N >= 42) {
        num = N + 1;
    } else {
        num = N;
    }
    // Output with zero-padding to 3 digits
    printf("AGC%03d\n", num);
    return 0;
}
