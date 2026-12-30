#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
typedef unsigned long long ull;
typedef pair<ull,ull> P;
static char s[12][10005];
static int sl[12];
static P t1[10005], t2[10005], tmp[10005];
static ull pw1[10005], pw2[10005];
static const ull B1=131, B2=137;
P pref;
void buildHashes(const char*str,int n,int L,P*out){
    ull h1=0,h2=0;
    for(int i=0;i<n;i++){
        h1=h1*B1+(ull)(str[i]-'a'+1);
        h2=h2*B2+(ull)(str[i]-'a'+1);
        if(i>=L){ h1-=pw1[L]*(ull)(str[i-L]-'a'+1); h2-=pw2[L]*(ull)(str[i-L]-'a'+1); }
        if(i>=L-1) out[i-L+1]=make_pair(h1,h2);
    }
}
int main(){
    pw1[0]=pw2[0]=1;
    for(int i=1;i<=10001;i++){ pw1[i]=pw1[i-1]*B1; pw2[i]=pw2[i-1]*B2; }
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int K; scanf("%d",&K);
        int mn=1000000000;
        for(int i=0;i<K;i++){ scanf("%s",s[i]); sl[i]=strlen(s[i]); if(sl[i]<mn) mn=sl[i]; }
        if(K==1){ printf("%d\n",sl[0]); continue; }
        int lo=1,hi=mn,ans=0;
        while(lo<=hi){
            int mid=(lo+hi)/2;
            buildHashes(s[0],sl[0],mid,t1);
            int na=sl[0]-mid+1;
            sort(t1,t1+na);
            int cur=na;
            bool ok=true;
            for(int k=1;k<K && ok;k++){
                buildHashes(s[k],sl[k],mid,t2);
                int nb=sl[k]-mid+1;
                sort(t2,t2+nb);
                int nc=(int)(set_intersection(t1,t1+cur,t2,t2+nb,tmp)-tmp);
                if(nc==0){ ok=false; break; }
                for(int i=0;i<nc;i++) t1[i]=tmp[i];
                cur=nc;
            }
            if(ok){ ans=mid; lo=mid+1; } else hi=mid-1;
        }
        printf("%d\n",ans);
    }
    return 0;
}
