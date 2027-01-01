#include <bits/stdc++.h>
using namespace std;
long long p8_[20];
long long no49(long long X){
    if(X<0) return 0;
    string s=to_string(X);
    int L=s.size();
    long long res=0, tight=1;
    for(int i=0;i<L;i++){
        int d=s[i]-'0';
        long long less=0;
        for(int v=0;v<d;v++) if(v!=4&&v!=9) less++;
        res += less*p8_[L-1-i];
        if(d==4||d==9){ tight=0; break; }
    }
    if(tight) res++;
    return res;
}
int main(){
    p8_[0]=1; for(int i=1;i<20;i++) p8_[i]=p8_[i-1]*8;
    long long A,B; if(!(cin>>A>>B)) return 0;
    long long tot=B-A+1;
    long long good=no49(B)-no49(A-1);
    cout<<(tot-good)<<"\n";
    return 0;
}
