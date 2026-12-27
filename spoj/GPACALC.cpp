#include <bits/stdc++.h>
using namespace std;

// Grade to value mapping
int grade_value(char grade) {
    switch (grade) {
        case 'S': return 10;
        case 'A': return 9;
        case 'B': return 8;
        case 'C': return 7;
        case 'D': return 6;
        case 'E': return 5;
        default: return 0; // Should not happen
    }
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int total_credits = 0;
        int total_points = 0;
        for (int i = 0; i < n; ++i) {
            int credits;
            char grade;
            cin >> credits >> grade;
            total_credits += credits;
            total_points += credits * grade_value(grade);
        }
        double gpa = (double)total_points / total_credits;
        printf("%.2f\n", gpa);
    }
    return 0;
}
