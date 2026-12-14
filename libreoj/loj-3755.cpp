#include <bits/stdc++.h>
using namespace std;

int N;
vector<int> T, B;
const int INF=1e9;
vector<vector<vector<int>>> memo;

int solve(int i,int jj,int mask){
    if(i>N) return 0;
    int &res=memo[i][jj][mask];
    if(res!=INF) return res;
    int j=(jj==16)?0:(i+jj-8);
    if(mask&1){
        int njj=(jj==16)?16:jj-1;
        res=solve(i+1,njj,mask>>1);
        return res;
    }
    res=INF;
    int hi=min(N,i+7);
    for(int k=i;k<=hi;k++){
        if((mask>>(k-i))&1) continue;
        bool ok=true;
        for(int p=i;p<=k;p++){
            bool served=(p<i)||((p-i<8)&&((mask>>(p-i))&1));
            if(!served && B[p]<k-p){ ok=false; break; }
        }
        if(!ok) continue;
        int cost=(j==0)?0:(T[j]^T[k]);
        int nm=mask|(1<<(k-i));
        int njj=k-i+8;
        res=min(res,cost+solve(i,njj,nm));
    }
    return res;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int C; cin>>C;
    while(C--){
        cin>>N;
        T.assign(N+1,0); B.assign(N+1,0);
        for(int i=1;i<=N;i++) cin>>T[i]>>B[i];
        memo.assign(N+2, vector<vector<int>>(17, vector<int>(256,INF)));
        cout<<solve(1,16,0)<<"\n";
    }
    return 0;
}
// Time: O(N*17*256*8), Memory: O(N*17*256)
