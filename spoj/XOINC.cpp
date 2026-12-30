#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<int> c(N+1); for(int i=1;i<=N;i++) scanf("%d",&c[i]);
    // S[m] = sum of the LAST m coins
    vector<int> S(N+1,0);
    for(int m=1;m<=N;m++) S[m]=S[m-1]+c[N-m+1];
    // f[m][j]: best value for player to move with m coins left (last m), limit j
    vector<vector<int>> f(N+1, vector<int>(N+2,0));
    vector<vector<int>> M(N+1, vector<int>(N+2,0));
    for(int m=1;m<=N;m++){
        M[m][0]=2000000000;
        for(int k=1;k<=m;k++){
            int t=k, rem=m-k;
            int val = (t>=rem)? S[rem] : f[rem][t];
            M[m][k]=min(M[m][k-1], val);
        }
        for(int j=1;j<=m;j++){
            int k=min(2*j,m);
            f[m][j]=S[m]-M[m][k];
        }
        for(int j=m+1;j<=N+1;j++) f[m][j]=S[m];
    }
    printf("%d\n", f[N][1]);
    return 0;
}
