#include <cstdio>
#include <algorithm>
#include <cstring>
static bool comp[10000001];
int main(){
    comp[0]=comp[1]=true;
    for(int i=2;(long long)i*i<=10000000;i++) if(!comp[i])
        for(long long j=(long long)i*i;j<=10000000;j+=i) comp[j]=true;
    int t; if(scanf("%d",&t)!=1) return 0;
    char buf[16];
    while(t--){
        long long n; scanf("%lld",&n);
        int len=0; char d[12];
        long long x=n;
        while(x>0){ d[len++]=(char)('0'+x%10); x/=10; }
        std::sort(d,d+len);
        long long cnt=0;
        do {
            if(d[0]=='0') continue;
            long long v=0;
            for(int i=0;i<len;i++) v=v*10+(d[i]-'0');
            if(!comp[v]) cnt++;
            int k=len-1; while(k>0 && d[k-1]>=d[k]) k--; /* not used */
        } while(std::next_permutation(d,d+len));
        printf("%lld\n", cnt);
    }
    return 0;
}
