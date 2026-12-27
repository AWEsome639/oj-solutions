#include <bits/stdc++.h>
using namespace std;
int main(){
    string A,B; int K;
    if(!(cin>>A)) return 0;
    cin>>B>>K;
    int n=A.size(), m=B.size();
    const int INF=1e9;
    vector<int> prev(m+1), cur(m+1);
    for(int j=0;j<=m;j++) prev[j]=j*K;
    for(int i=1;i<=n;i++){
        cur[0]=i*K;
        for(int j=1;j<=m;j++){
            int cost=abs((int)A[i-1]-(int)B[j-1]);
            int best=prev[j-1]+cost;
            best=min(best, prev[j]+K);
            best=min(best, cur[j-1]+K);
            cur[j]=best;
        }
        swap(prev,cur);
    }
    printf("%d\n", prev[m]);
    return 0;
}
