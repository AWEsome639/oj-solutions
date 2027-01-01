#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int LIM = 20000000;
    vector<unsigned char> comp((LIM>>3)+2, 0);
    vector<int> primes; primes.reserve(1300000);
    vector<unsigned short> d(LIM+1, 0);
    vector<unsigned char> cnt(LIM+1, 0);
    auto setc=[&](int x){ comp[x>>3] |= (unsigned char)(1u<<(x&7)); };
    auto getc=[&](int x)->bool{ return (comp[x>>3]>>(x&7))&1; };
    d[1]=1; cnt[1]=0;
    for(int i=2;i<=LIM;i++){
        if(!getc(i)){ primes.push_back(i); d[i]=2; cnt[i]=1; }
        for(size_t k=0;k<primes.size();k++){
            int p=primes[k];
            long long v=1LL*i*p;
            if(v>LIM) break;
            setc((int)v);
            if(i%p==0){
                int c=cnt[i];
                d[(int)v]=(unsigned short)((int)d[i]/(c+1)*(c+2));
                cnt[(int)v]=(unsigned char)(c+1);
                break;
            } else {
                d[(int)v]=(unsigned short)(min(65535,(int)d[i]*2));
                cnt[(int)v]=1;
            }
        }
    }
    // losing positions: n is losing iff no losing in [n-d[n], n-1]
    vector<unsigned char> lose((LIM>>3)+2, 0);
    auto setl=[&](int x){ lose[x>>3] |= (unsigned char)(1u<<(x&7)); };
    auto getl=[&](int x)->bool{ return (lose[x>>3]>>(x&7))&1; };
    // n=0 is losing
    setl(0);
    int lastLosing=0;
    for(int n=1;n<=LIM;n++){
        long long lo=(long long)n - (long long)d[n];
        if(lo<0) lo=0;
        if((long long)lastLosing < lo){ setl(n); lastLosing=n; }
    }
    int T; if(!(cin>>T)) return 0;
    string out; out.reserve((size_t)T*6);
    while(T--){
        int n; cin>>n;
        if(getl(n)) out+="Vinit\n"; else out+="Ada\n";
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
