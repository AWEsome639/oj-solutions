#include <bits/stdc++.h>
using namespace std;

int id(char c){
    if(c=='A') return 0;
    if(c=='T') return 1;
    if(c=='G') return 2;
    return 3;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    string a,b; cin>>a>>b;
    int n=a.size(), m=b.size();
    int d[4][4];
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) cin>>d[i][j];
    int A,B; cin>>A>>B;
    const long long NEG=-(1LL<<60);
    vector<long long> prevF(m+1,NEG), prevG(m+1,NEG), prevH(m+1,NEG);
    prevF[0]=0;
    for(int i=1;i<=n;i++){
        vector<long long> nf(m+1,NEG), ng(m+1,NEG), nh(m+1,NEG);
        int ca=id(a[i-1]);
        for(int j=1;j<=m;j++){
            int cb=id(b[j-1]);
            long long best=max(prevF[j-1], max(prevG[j-1], prevH[j-1]));
            if(best>NEG) nf[j]=best+d[ca][cb];
            ng[j]=max(max(prevF[j]-A, prevH[j]-A), prevG[j]-B);
            long long open=max(nf[j-1], ng[j-1]);
            if(open>NEG) open=open-A;
            nh[j]=max(open, nh[j-1]-B);
        }
        prevF.swap(nf); prevG.swap(ng); prevH.swap(nh);
    }
    cout<<max(prevF[m], max(prevG[m], prevH[m]))<<"\n";
    return 0;
}
// Time: O(nm), Memory: O(m)
