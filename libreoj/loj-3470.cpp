#include <bits/stdc++.h>
using namespace std;
int N;
struct BIT {
    vector<int> t; int total=0;
    BIT(int n):t(n+2,0){}
    void add(int i,int v){total+=v;for(;i<=N;i+=i&-i)t[i]+=v;}
    int sum(int i){int r=0;for(;i>0;i-=i&-i)r+=t[i];return r;}
    int less(int i){return sum(i-1);}
    int greater(int i){return total-sum(i);}
};
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>N;
    vector<int> H(N+1), pos(N+1);
    for(int i=1;i<=N;++i){cin>>H[i];pos[H[i]]=i;}
    vector<long long> dp(N+1, LLONG_MAX/4);
    dp[0]=0;
    for(int i=1;i<=N;++i){
        BIT B(N), P(N);
        for(int v=1;v<=i;++v) P.add(pos[v],1);
        long long internal=0, cross=0;
        for(int j=i-1;j>=0;--j){
            int v=j+1;
            P.add(pos[v],-1);
            internal += B.greater(pos[v]);
            cross -= B.less(pos[v]);
            B.add(pos[v],1);
            cross += P.greater(pos[v]);
            if(dp[j]+internal+cross < dp[i]) dp[i]=dp[j]+internal+cross;
        }
    }
    cout<<dp[N]<<"\n";
    return 0;
}
// Time: O(N^2 log N), Memory: O(N)
