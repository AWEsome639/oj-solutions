#include <bits/stdc++.h>
using namespace std;

// Function to check if triangle with sides a, b, c has a right angle at B
// That is, angle ABC = 90 degrees
// Sides: AB, BC, CA
// At B, the two sides meeting are AB and BC, so CA is opposite angle B
bool is_right_angle_at_B(int AB, int BC, int CA) {
    // Check if AB^2 + BC^2 == CA^2
    return AB * AB + BC * BC == CA * CA;
}

int main() {
    int AB, BC, CA;
    cin >> AB >> BC >> CA;

    // The right angle is at B, so sides AB and BC are the legs, CA is hypotenuse
    // Area = (1/2) * AB * BC
    // But let's check if the triangle is valid and right-angled at B
    if (!is_right_angle_at_B(AB, BC, CA)) {
        // If not, the input is invalid as per problem statement, but constraints guarantee validity
        cout << 0 << endl;
        return 0;
    }

    int area = AB * BC / 2;
    cout << area << endl;
    return 0;
}
