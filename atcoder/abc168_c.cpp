#include <bits/stdc++.h>
using namespace std;

// Compute the distance between the endpoints of the hour and minute hands
int main() {
    // Input: lengths of hour and minute hands, and time (H hours, M minutes)
    int A, B, H, M;
    cin >> A >> B >> H >> M;

    // Calculate angles (in degrees) from 12 o'clock for each hand
    // Hour hand: 360 degrees in 12 hours => 30 degrees per hour, 0.5 per minute
    // Minute hand: 360 degrees in 60 minutes => 6 degrees per minute
    double hour_angle = H * 30.0 + M * 0.5;
    double minute_angle = M * 6.0;

    // Find the absolute difference between the two angles
    double angle_diff = fabs(hour_angle - minute_angle);

    // Convert angle to radians for cosine
    double rad = angle_diff * M_PI / 180.0;

    // Use the law of cosines to find the distance
    double dist = sqrt(A * A + B * B - 2 * A * B * cos(rad));

    // Output with sufficient precision
    cout << fixed << setprecision(20) << dist << endl;

    return 0;
}
