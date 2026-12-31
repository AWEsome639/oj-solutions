#include <cstdio>
#include <cstring>
#include <cstdlib>
using namespace std;
static const int MAXN = 100005;
static int n, q;
static int a[MAXN];
static int *fw[30];
static char buf[1<<16]; static int blen=0;
static inline void outull(unsigned long long v){
    char tmp[24]; int k=0;
    if(v==0) tmp[k++]='0';
    while(v){ tmp[k++]=(char)('0'+v%10); v/=10; }
    while(k) buf[blen++]=tmp[--k];
    if(blen > (1<<16)-30){ fwrite(buf,1,blen,stdout); blen=0; }
}
static inline void outc(char c){ buf[blen++]=c; if(blen>(1<<16)-30){fwrite(buf,1,blen,stdout); blen=0;} }
static char rbuf[1<<16]; static int rpos=0, rlen=0;
static inline int gc(){
    if(rpos>=rlen){ rlen=(int)fread(rbuf,1,sizeof(rbuf),stdin); rpos=0; if(rlen<=0) return -1; }
    return (unsigned char)rbuf[rpos++];
}
static inline int ri(){
    int c=gc(); while(c!=-1 && (c<'0'||c>'9') && c!='-') c=gc();
    int sg=1; if(c=='-'){ sg=-1; c=gc(); }
    int x=0; while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=gc(); }
    return x*sg;
}
static int opbuf[8];
static inline int rop(){
    int c=gc(); while(c==' '||c=='\n'||c=='\r'||c=='\t') c=gc();
    int k=0; while(c>' ' && c!=-1){ if(k<7) opbuf[k++]=c; c=gc(); }
    opbuf[k]=0;
    if(opbuf[0]=='X') return 1;
    if(opbuf[0]=='O') return 2;
    return 3;
}
static inline void fadd(int *f, int i, int d){ while(i<=n){ f[i]+=d; i+=i&-i; } }
static inline int fsum(int *f, int i){ int s=0; while(i>0){ s+=f[i]; i-=i&-i; } return s; }
int main(){
    n=ri(); q=ri();
    if(n<=0) return 0;
    for(int b=0;b<30;b++) fw[b]=(int*)calloc((size_t)n+2,sizeof(int));
    for(int i=1;i<=n;i++){
        a[i]=ri();
        for(int b=0;b<30;b++) if((a[i]>>b)&1) fw[b][i]=1;
    }
    for(int b=0;b<30;b++){
        int *f=fw[b];
        for(int i=1;i<=n;i++){ int j=i+(i&-i); if(j<=n) f[j]+=f[i]; }
    }
    for(int t=0;t<q;t++){
        int type=ri();
        if(type==1){
            int x=ri(), i=ri();
            int old=a[i];
            if(old!=x){
                for(int b=0;b<30;b++){
                    int ob=(old>>b)&1, nb=(x>>b)&1;
                    if(ob!=nb) fadd(fw[b], i, nb-ob);
                }
                a[i]=x;
            }
        } else {
            int op=rop();
            int l=ri(), r=ri();
            if(l>r){ int tmp=l; l=r; r=tmp; }
            if(l==r){ outull(0); outc('\n'); continue; }
            long long cnt=l==r?0:(long long)(r-l+1);
            unsigned long long ans=0;
            for(int b=0;b<30;b++){
                long long c=(long long)(fsum(fw[b],r)-fsum(fw[b],l-1));
                unsigned long long pairs;
                if(op==1) pairs=(unsigned long long)(c*(cnt-c));
                else if(op==2) pairs=(unsigned long long)(cnt*(cnt-1)/2 - (cnt-c)*(cnt-c-1)/2);
                else pairs=(unsigned long long)(c*(c-1)/2);
                if(pairs) ans += pairs * (1ULL<<b);
            }
            outull(ans); outc('\n');
        }
    }
    if(blen) fwrite(buf,1,blen,stdout);
    return 0;
}
