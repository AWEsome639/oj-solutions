#include <bits/stdc++.h>
using namespace std;
const long long P=1000000007;
long long pw(long long a,long long b){ long long r=1; a%=P; while(b){ if(b&1)r=r*a%P; a=a*a%P; b>>=1; } return r; }
long long modAbs(const string& s,int& sign){
    sign=1; int i=0;
    if(s[0]=='-'){ sign=-1; i=1; }
    else if(s[0]=='+'){ i=1; }
    long long r=0;
    for(;i<(int)s.size();i++) r=(r*10+(s[i]-'0'))%P;
    return r;
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    string A,B; cin>>A>>B;
    int sa,sb;
    long long aa=modAbs(A,sa), bb=modAbs(B,sb);
    if(bb==0){ cout<<"No Solution!\n"; return 0; }
    long long inv=pw(bb,P-2);
    long long r=aa*inv%P;
    int sign=sa*sb;
    if(sign<0){
        if(r==0) cout<<0<<"\n";
        else cout<<"-"<<r<<"\n";
    } else cout<<r<<"\n";
    return 0;
}
// Time: O(|A|+|B|), Memory: O(1)
