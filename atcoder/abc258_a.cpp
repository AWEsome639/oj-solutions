#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int K;
    cin >> K;
    int start_hour = 21;
    int hour = start_hour + K / 60;
    int minute = K % 60;
    // Output in HH:MM format with leading zeros
    printf("%02d:%02d\n", hour, minute);
    return 0;
}
