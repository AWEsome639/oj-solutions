#include <bits/stdc++.h>
using namespace std;
const int MOD=998244353, G=3;
int modpow(long long a,long long e){
    long long r=1;
    while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1; }
    return (int)r;
}
void ntt(vector<int>& a, bool inv){
    int n=(int)a.size();
    for(int i=1,j=0;i<n;i++){
        int bit=n>>1;
        for(; j&bit; bit>>=1) j^=bit;
        j^=bit;
        if(i<j) swap(a[i],a[j]);
    }
    for(int len=2; len<=n; len<<=1){
        int wlen=modpow(G,(MOD-1)/len);
        if(inv) wlen=modpow(wlen, MOD-2);
        int half=len>>1;
        for(int i=0;i<n;i+=len){
            long long w=1;
            for(int j=0;j<half;j++){
                int u=a[i+j];
                int v=(int)(a[i+j+half]*w % MOD);
                int x=u+v; if(x>=MOD) x-=MOD;
                int y=u-v; if(y<0) y+=MOD;
                a[i+j]=x; a[i+j+half]=y;
                w = w*wlen % MOD;
            }
        }
    }
    if(inv){
        int ninv=modpow(n, MOD-2);
        for(int &x: a) x=(int)((long long)x*ninv%MOD);
    }
}
vector<int> toChunks(const string& s){
    vector<int> v;
    int n=(int)s.size();
    for(int i=n-1;i>=0;i-=2){
        int val=s[i]-'0';
        if(i-1>=0) val += (s[i-1]-'0')*10;
        v.push_back(val);
    }
    while(v.size()>1 && v.back()==0) v.pop_back();
    return v;
}
string mulBig(const string& sa, const string& sb){
    vector<int> a=toChunks(sa), b=toChunks(sb);
    if((a.size()==1 && a[0]==0) || (b.size()==1 && b[0]==0)) return "0";
    int na=(int)a.size(), nb=(int)b.size();
    vector<int> res;
    if((long long)na*nb <= 60000){
        vector<long long> tmp(na+nb-1,0);
        for(int i=0;i<na;i++){
            long long ai=a[i];
            for(int j=0;j<nb;j++) tmp[i+j] += ai*b[j];
        }
        long long carry=0;
        for(int i=0;i<na+nb-1;i++){
            long long cur=tmp[i]+carry;
            res.push_back((int)(cur%100));
            carry=cur/100;
        }
        while(carry){ res.push_back((int)(carry%100)); carry/=100; }
    } else {
        int sz=1;
        while(sz < na+nb-1) sz<<=1;
        vector<int> fa(sz,0), fb(sz,0);
        for(int i=0;i<na;i++) fa[i]=a[i];
        for(int i=0;i<nb;i++) fb[i]=b[i];
        ntt(fa,false); ntt(fb,false);
        for(int i=0;i<sz;i++) fa[i]=(int)((long long)fa[i]*fb[i]%MOD);
        ntt(fa,true);
        long long carry=0;
        for(int i=0;i<na+nb-1;i++){
            long long cur=fa[i]+carry;
            res.push_back((int)(cur%100));
            carry=cur/100;
        }
        while(carry){ res.push_back((int)(carry%100)); carry/=100; }
    }
    while(res.size()>1 && res.back()==0) res.pop_back();
    string out;
    out.reserve(res.size()*2);
    out += to_string(res.back());
    for(int i=(int)res.size()-2;i>=0;i--){
        if(res[i]<10) out += '0';
        out += to_string(res[i]);
    }
    return out;
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n;
    if(!(cin>>n)) return 0;
    string sa, sb, out;
    out.reserve((size_t)n*20002);
    while(n--){
        cin >> sa >> sb;
        out += mulBig(sa, sb);
        out += '\n';
    }
    cout << out;
    return 0;
}
