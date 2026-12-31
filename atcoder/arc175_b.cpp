#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    ll N,A,B; string S;
    cin>>N>>A>>B>>S;
    ll bal=0, k=0; // k: unmatched ')' count, bal tracks unmatched '(' count later
    // standard: k = unmatched close, m = unmatched open
    ll opens=0; // stack of '(' not matched
    for(char ch: S){
        if(ch=='(') opens++;
        else { if(opens>0) opens--; else k++; }
    }
    ll m = opens;
    ll p = min(k,m);
    ll unit = min(A, 2*B);
    ll cost = ((p+1)/2)*unit + ((max(k,m)-p)/2)*B;
    cout<<cost<<"\n";
    return 0;
}
