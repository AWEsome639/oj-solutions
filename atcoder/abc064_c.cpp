#include <bits/stdc++.h>
using namespace std;

// Color ranges:
// 0: 1-399      gray
// 1: 400-799    brown
// 2: 800-1199   green
// 3: 1200-1599  cyan
// 4: 1600-1999  blue
// 5: 2000-2399  yellow
// 6: 2400-2799  orange
// 7: 2800-3199  red
// >=3200: free color

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for(int i=0; i<N; ++i) cin >> a[i];

    set<int> color;
    int free_cnt = 0;
    for(int i=0; i<N; ++i) {
        if(a[i] >= 3200) {
            ++free_cnt;
        } else {
            int c = a[i] / 400;
            color.insert(c);
        }
    }
    int min_color = max(1, (int)color.size());
    int max_color = (int)color.size() + free_cnt;
    cout << min_color << " " << max_color << endl;
    return 0;
}
