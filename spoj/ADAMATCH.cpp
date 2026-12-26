#include <bits/stdc++.h>
using namespace std;
static const int MOD=998244353, G=3;
static int modpow(long long a,long long e){
    long long r=1;
    while(e){ if(e&1) r=r*a%MOD; a=a*a%MOD; e>>=1; }
    return (int)r;
}
static void ntt(vector<int>& a, bool invert){
    int n=a.size();
    for(int i=1,j=0;i<n;i++){
        int bit=n>>1;
        for(; j&bit; bit>>=1) j^=bit;
        j^=bit;
        if(i<j) swap(a[i],a[j]);
    }
    for(int len=2; len<=n; len<<=1){
        int wlen=modpow(G,(MOD-1)/len);
        if(invert) wlen=modpow(wlen,MOD-2);
        for(int i=0;i<n;i+=len){
            long long w=1;
            int half=len>>1;
            for(int j=0;j<half;j++){
                int u=a[i+j];
                int v=(int)(a[i+j+half]*w%MOD);
                int x=u+v; if(x>=MOD)x-=MOD;
                int y=u-v; if(y<0)y+=MOD;
                a[i+j]=x; a[i+j+half]=y;
                w=w*wlen%MOD;
            }
        }
    }
    if(invert){
        int invn=modpow(n,MOD-2);
        for(int i=0;i<n;i++) a[i]=(int)((long long)a[i]*invn%MOD);
    }
}
int main(){
    static char s[500005], r[500005];
    if(scanf("%s %s",s,r)!=2) return 0;
    int n=strlen(s), m=strlen(r);
    int sz=1;
    while(sz < n+m-1) sz<<=1;
    vector<int> a(sz), b(sz), match(n-m+1,0);
    const char bases[4]={'A','C','G','T'};
    for(int c=0;c<4;c++){
        fill(a.begin(),a.end(),0);
        fill(b.begin(),b.end(),0);
        for(int i=0;i<n;i++) if(s[i]==bases[c]) a[i]=1;
        for(int j=0;j<m;j++) if(r[j]==bases[c]) b[m-1-j]=1;
        ntt(a,false); ntt(b,false);
        for(int i=0;i<sz;i++) a[i]=(int)((long long)a[i]*b[i]%MOD);
        ntt(a,true);
        for(int k=0;k<=n-m;k++){
            match[k]+=a[k+m-1];
        }
    }
    int ans=m;
    for(int k=0;k<=n-m;k++) ans=min(ans, m-match[k]);
    printf("%d\n",ans);
    return 0;
}
