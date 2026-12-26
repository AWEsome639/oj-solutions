#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll parseCents(const string& s, int scale){
    // parse decimal with up to 'scale' fractional digits into integer *10^scale
    size_t dot=s.find('.');
    string ip = dot==string::npos ? s : s.substr(0,dot);
    string fp = dot==string::npos ? "" : s.substr(dot+1);
    while((int)fp.size()<scale) fp.push_back('0');
    if((int)fp.size()>scale) fp=fp.substr(0,scale);
    ll v=0;
    for(char c: ip) if(isdigit(c)) v=v*10+(c-'0');
    ll f=0;
    for(char c: fp) f=f*10+(c-'0');
    ll mul=1; for(int i=0;i<scale;i++) mul*=10;
    return v*mul+f;
}
static string fmtCents(ll cents){
    ll d=cents/100, c=cents%100;
    char buf[64];
    snprintf(buf,sizeof(buf),"%lld.%02lld", d, c);
    return string(buf);
}
int main(){
    string Pstr, Istr; int C;
    int tc=0;
    while(cin >> Pstr >> Istr >> C){
        if(C==0 && Pstr=="0.00" && Istr=="0.00") break;
        tc++;
        ll cents=parseCents(Pstr, 2);
        ll I100=parseCents(Istr, 2); // percentage * 100
        ll denom=10000LL * C;
        for(int i=0;i<C;i++){
            ll interest = cents * I100 / denom;
            cents += interest;
        }
        printf("Case %d. $%s at %s%% APR compounded %d times yields $%s\n",
               tc, fmtCents(parseCents(Pstr,2)).c_str(), Istr.c_str(), C, fmtCents(cents).c_str());
    }
    return 0;
}
