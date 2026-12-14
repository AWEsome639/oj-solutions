#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
typedef vector<vector<long long>> Mat;
Mat mul(const Mat&A,const Mat&B,int S){
    Mat C(S,vector<long long>(S,0));
    for(int i=0;i<S;i++) for(int k=0;k<S;k++) if(A[i][k])
        for(int j=0;j<S;j++) C[i][j]=(C[i][j]+A[i][k]*B[k][j])%MOD;
    return C;
}
long long pw(long long a,long long b){long long r=1;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;}
int n; long long t; int k;
map<vector<int>,int> id;
vector<vector<int>> states;
int main(){
    scanf("%d %lld %d",&n,&t,&k);
    vector<int> init(n,1);
    queue<vector<int>> q;
    id[init]=0; states.push_back(init); q.push(init);
    while(!q.empty()){
        auto g=q.front();q.pop();
        vector<int> grp(n); int pos=0;
        for(int gi=0;gi<(int)g.size();gi++) for(int tt=0;tt<g[gi];tt++) grp[pos++]=gi;
        for(int ii=0;ii<n;ii++) for(int jj=0;jj<n;jj++){
            int gi=grp[ii], gj=grp[jj];
            vector<int> ng=g;
            if(gi!=gj){
                ng[gi]++; ng[gj]--;
                sort(ng.rbegin(),ng.rend());
                while(!ng.empty()&&ng.back()==0) ng.pop_back();
            }
            if(!id.count(ng)){ id[ng]=states.size(); states.push_back(ng); q.push(ng); }
        }
    }
    int S=states.size();
    long long invn=pw(n,MOD-2), invn2=invn*invn%MOD;
    Mat M(S,vector<long long>(S,0));
    for(int u=0;u<S;u++){
        auto g=states[u];
        vector<int> grp(n); int pos=0;
        for(int gi=0;gi<(int)g.size();gi++) for(int tt=0;tt<g[gi];tt++) grp[pos++]=gi;
        vector<long long> cnt(S,0);
        for(int ii=0;ii<n;ii++) for(int jj=0;jj<n;jj++){
            int gi=grp[ii], gj=grp[jj];
            if(gi==gj){ cnt[u]++; continue; }
            vector<int> ng=g; ng[gi]++; ng[gj]--;
            sort(ng.rbegin(),ng.rend());
            while(!ng.empty()&&ng.back()==0) ng.pop_back();
            cnt[id[ng]]++;
        }
        for(int v=0;v<S;v++) M[u][v]=cnt[v]%MOD*invn2%MOD;
    }
    Mat R(S,vector<long long>(S,0));
    for(int i=0;i<S;i++) R[i][i]=1;
    Mat base=M;
    long long e=t;
    while(e){ if(e&1) R=mul(R,base,S); base=mul(base,base,S); e>>=1; }
    long long ans=0;
    for(int v=0;v<S;v++) if((int)states[v].size()>=k) ans=(ans+R[0][v])%MOD;
    printf("%lld\n",ans);
    return 0;
}
// Time: O(S^3 log t), Memory: O(S^2), S <= number of partitions of n
