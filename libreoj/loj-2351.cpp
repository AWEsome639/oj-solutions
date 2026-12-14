#include <bits/stdc++.h>
using namespace std;
int L,Q,sz;
vector<long long> sum;
string T;
vector<char> sufQ;
long long solve(int node,int d){
    if(d==L) return sum[node];
    if(sufQ[d]) return sum[node];
    if(T[d]=='?') return solve(node*2,d+1)+solve(node*2+1,d+1);
    return solve(node*2+(T[d]-'0'),d+1);
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin>>L>>Q;
    string S; cin>>S;
    sz=1<<L;
    sum.assign(2*sz,0);
    for(int i=0;i<sz;i++) sum[sz+i]=S[i]-'0';
    for(int i=sz-1;i>=1;i--) sum[i]=sum[i*2]+sum[i*2+1];
    while(Q--){
        cin>>T;
        sufQ.assign(L+1,1);
        for(int d=L-1;d>=0;d--) sufQ[d]=sufQ[d+1]&&(T[d]=='?');
        cout<<solve(1,0)<<"\n";
    }
    return 0;
}
// Time: O(2^L + visited nodes), Memory: O(2^L)
