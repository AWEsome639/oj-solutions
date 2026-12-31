#include <cstdio>
#include <cstring>
#include <string>
using namespace std;
typedef unsigned long long ull;
int mapch[128];
char s[128];
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=1;tc<=T;tc++){
        if(scanf("%s",s)!=1) break;
        memset(mapch,-1,sizeof(mapch));
        int len=strlen(s),d=0;
        mapch[(int)s[0]]=1; d=1;
        for(int i=1;i<len;i++){
            int c=(int)s[i];
            if(mapch[c]<0){ mapch[c]= (d==1?0:d); d++; }
        }
        int base=d<2?2:d;
        ull v=0;
        for(int i=0;i<len;i++) v = v*(ull)base + (ull)mapch[(int)s[i]];
        printf("Case #%d: %llu\n",tc,v);
    }
    return 0;
}
