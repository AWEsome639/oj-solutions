#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,m,T;
    scanf("%d %d %d",&n,&m,&T);
    vector<vector<long long>> a(n+1, vector<long long>(m+1));
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            scanf("%lld",&a[i][j]);
    vector<vector<int>> bad(n, vector<int>(m,0));
    for(int i=1;i<n;i++)
        for(int j=1;j<m;j++)
            if(a[i][j]+a[i+1][j+1] != a[i][j+1]+a[i+1][j])
                bad[i][j]=1;
    vector<vector<int>> ps(n, vector<int>(m,0));
    for(int i=1;i<n;i++)
        for(int j=1;j<m;j++)
            ps[i][j]=bad[i][j]+ps[i-1][j]+ps[i][j-1]-ps[i-1][j-1];
    while(T--){
        int x,y,k;
        scanf("%d %d %d",&x,&y,&k);
        if(k==1){ printf("Y\n"); continue; }
        int r2=x+k-2, c2=y+k-2;
        int cnt=ps[r2][c2]-ps[x-1][c2]-ps[r2][y-1]+ps[x-1][y-1];
        printf(cnt==0?"Y\n":"N\n");
    }
    return 0;
}
// Time: O(nm + T), Memory: O(nm)
