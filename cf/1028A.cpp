#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<string> a(n);
    for(int i=0;i<n;++i) cin >> a[i];
    int minr = n, maxr = -1, minc = m, maxc = -1;
    for(int i=0;i<n;++i) {
        for(int j=0;j<m;++j) {
            if(a[i][j]=='B') {
                minr=min(minr,i);
                maxr=max(maxr,i);
                minc=min(minc,j);
                maxc=max(maxc,j);
            }
        }
    }
    int row = (minr+maxr)/2+1;
    int col = (minc+maxc)/2+1;
    cout << row << " " << col << endl;
    return 0;
}