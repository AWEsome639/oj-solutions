#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;

static char line[1005];
static int up[1005];
static int hs[1005], ss[1005];
static long long pm[1005];
static long long cntp[4005];
static char buf[1<<24];

int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    size_t bo=0;
    while(T--){
        int n,m;
        scanf("%d %d",&n,&m);
        for(int p=0;p<=2*(n+m)+2;p++) cntp[p]=0;
        for(int j=0;j<=m;j++) up[j]=0;
        for(int i=1;i<=n;i++){
            scanf("%s", line);
            int cnt=0;
            for(int j=1;j<=m;j++){
                up[j] = (line[j-1]=='.') ? up[j]+1 : 0;
                int h=up[j], ls=j;
                while(cnt>0 && hs[cnt-1] >= h){ ls=ss[cnt-1]; cnt--; }
                if(h>0){
                    hs[cnt]=h; ss[cnt]=ls;
                    long long key=h-ls+1;
                    pm[cnt] = (cnt==0? key : (key>pm[cnt-1]?key:pm[cnt-1]));
                    cnt++;
                    long long val = pm[cnt-1] + j;
                    if(val>0) cntp[2*val]++;
                } else {
                    cnt=0;
                }
            }
        }
        for(int p=2;p<=2*(n+m);p++) if(cntp[p]>0){
            bo += snprintf(buf+bo, sizeof(buf)-bo, "%lld x %d\n", cntp[p], p);
        }
    }
    fwrite(buf,1,bo,stdout);
    return 0;
}
