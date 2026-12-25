#include <bits/stdc++.h>
// Check if any three points are collinear

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<pair<int,int>> pts(N);
    for(int i=0;i<N;++i) {
        cin >> pts[i].first >> pts[i].second;
    }
    // For every triple, check if they are collinear
    for(int i=0;i<N;++i) {
        for(int j=i+1;j<N;++j) {
            for(int k=j+1;k<N;++k) {
                int x1 = pts[i].first, y1 = pts[i].second;
                int x2 = pts[j].first, y2 = pts[j].second;
                int x3 = pts[k].first, y3 = pts[k].second;
                // Area of triangle = 0 <=> collinear
                // (x2-x1)*(y3-y1) - (y2-y1)*(x3-x1) == 0
                int dx1 = x2 - x1, dy1 = y2 - y1;
                int dx2 = x3 - x1, dy2 = y3 - y1;
                if(dx1 * dy2 - dy1 * dx2 == 0) {
                    cout << "Yes" << endl;
                    return 0;
                }
            }
        }
    }
    cout << "No" << endl;
    return 0;
}
