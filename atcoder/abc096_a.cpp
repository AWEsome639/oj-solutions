#include <bits/stdc++.h>
using namespace std;

// Check if a given year is a leap year
bool is_leap(int year) {
    // Leap year if divisible by 4 and (not divisible by 100 or divisible by 400)
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

// Number of days in each month for 2018 (not a leap year)
const int days_in_month[13] = {
    0, // dummy for 1-based index
    31, // Jan
    28, // Feb
    31, // Mar
    30, // Apr
    31, // May
    30, // Jun
    31, // Jul
    31, // Aug
    30, // Sep
    31, // Oct
    30, // Nov
    31  // Dec
};

int main() {
    int a, b;
    cin >> a >> b;
    int cnt = 0;
    // For each month from 1 to a
    for (int m = 1; m <= a; ++m) {
        int d = m; // Takahashi day: month == day
        // If current month is the last month, do not exceed b
        if (m == a && d > b) break;
        // Check if d is a valid day in month m
        if (d <= days_in_month[m]) {
            if (m < a || (m == a && d <= b)) {
                ++cnt;
            }
        }
    }
    cout << cnt << endl;
    return 0;
}
