#include <bits/stdc++.h>
using namespace std;
const long long MOD1=1000000007, MOD2=1000000009, B=91138233;

int N;
vector<vector<int>> a;
vector<int> pos, ver;
vector<vector<long long>> h1, h2;
vector<long long> pw1, pw2;

int readInt(){
    int c=getchar();
    while(c!=EOF && (c<'0'||c>'9') && c!='-') c=getchar();
    if(c==EOF) return -1;
    int sign=1;
    if(c=='-'){sign=-1;c=getchar();}
    int x=0;
    while(c>='0'&&c<='9'){x=x*10+(c-'0');c=getchar();}
    return x*sign;
}

struct Cmp{
    int lcp(int i,int j){
        int li=(int)a[i].size()-pos[i];
        int lj=(int)a[j].size()-pos[j];
        int lo=0, hi=min(li,lj), ans=0;
        while(lo<=hi){
            int mid=(lo+hi)/2;
            if(mid==0){ans=0;lo=mid+1;continue;}
            long long x1=((h1[i][pos[i]+mid]-h1[i][pos[i]]*pw1[mid])%MOD1+MOD1)%MOD1;
            long long y1=((h1[j][pos[j]+mid]-h1[j][pos[j]]*pw1[mid])%MOD1+MOD1)%MOD1;
            long long x2=((h2[i][pos[i]+mid]-h2[i][pos[i]]*pw2[mid])%MOD2+MOD2)%MOD2;
            long long y2=((h2[j][pos[j]+mid]-h2[j][pos[j]]*pw2[mid])%MOD2+MOD2)%MOD2;
            if(x1==y1&&x2==y2){ans=mid;lo=mid+1;} else hi=mid-1;
        }
        return ans;
    }
    bool operator()(const pair<int,int>& A,const pair<int,int>& B){
        int i=A.first,j=B.first;
        int li=(int)a[i].size()-pos[i];
        int lj=(int)a[j].size()-pos[j];
        int l=lcp(i,j);
        // exhausted = +inf: the not-yet-exhausted one is better (counterexample A=[3], B=[3,3,2,2])
        if(l==li&&l==lj) return false;
        if(l==li) return true;
        if(l==lj) return false;
        return a[i][pos[i]+l] > a[j][pos[j]+l];
    }
};

int main(){
    N=readInt();
    if(N<=0) return 0;              // EOF / empty input guard
    int maxL=1005;
    pw1.resize(maxL+1); pw2.resize(maxL+1);
    pw1[0]=pw2[0]=1;
    for(int i=1;i<=maxL;i++){
        pw1[i]=pw1[i-1]*B%MOD1;
        pw2[i]=pw2[i-1]*B%MOD2;
    }
    a.resize(N); pos.resize(N,0); ver.resize(N,0);
    h1.resize(N); h2.resize(N);
    for(int i=0;i<N;i++){
        int L=readInt(); a[i].resize(L);
        h1[i].resize(L+1,0); h2[i].resize(L+1,0);
        for(int k=0;k<L;k++){
            a[i][k]=readInt();
            h1[i][k+1]=(h1[i][k]*B+a[i][k])%MOD1;
            h2[i][k+1]=(h2[i][k]*B+a[i][k])%MOD2;
        }
    }
    priority_queue<pair<int,int>,vector<pair<int,int>>,Cmp> pq;
    for(int i=0;i<N;i++) pq.push(make_pair(i,0));
    bool first=true;
    while(!pq.empty()){
        pair<int,int> top=pq.top(); pq.pop();
        int i=top.first,v=top.second;
        if(v!=ver[i]) continue;
        if(pos[i]>=(int)a[i].size()) continue;
        if(!first) putchar(' ');
        first=false;
        printf("%d",a[i][pos[i]]);
        pos[i]++; ver[i]++;
        if(pos[i]<(int)a[i].size()) pq.push(make_pair(i,ver[i]));
    }
    putchar('\n');
    return 0;
}
// Time: O(S log N log L), Memory: O(S)
