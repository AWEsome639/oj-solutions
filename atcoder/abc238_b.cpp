#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for(int i=0; i<N; ++i) cin >> A[i];

    // Store cut positions (in degrees)
    vector<int> cuts;
    int pos = 0;
    cuts.push_back(pos); // initial cut at 0 degrees

    for(int i=0; i<N; ++i) {
        pos = (pos + A[i]) % 360;
        cuts.push_back(pos);
    }

    // Sort cut positions
    sort(cuts.begin(), cuts.end());

    // Find the largest angle between consecutive cuts
    int max_angle = 0;
    for(int i=0; i<cuts.size(); ++i) {
        int next = (i+1)%cuts.size();
        int angle = (cuts[next] - cuts[i] + 360) % 360;
        if(angle > max_angle) max_angle = angle;
    }

    cout << max_angle << endl;
    return 0;
}
