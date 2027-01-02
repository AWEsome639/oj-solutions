#include <cstdio>
#include <vector>
typedef long long ll;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    char *buf = new char[N+16];
    { int ch; int k=0; while((ch=getchar())!=EOF && k<N){ if(ch=='A'||ch=='B') buf[k++]=(char)ch; } }
    int v1 = (buf[0]=='A') ? 1 : -1;
    ll cnt=1;
    long long S=0, Sprev=0;
    for(int i=1;i<N;i++){
        Sprev = S;
        S += (buf[i]=='A') ? 1 : -1;
        long long a = Sprev + v1;
        long long b = S;
        int sa = (a>0)-(a<0);
        int sb = (b>0)-(b<0);
        if(sa != sb) cnt++;
    }
    printf("%lld\n", cnt);
    delete[] buf;
    return 0;
}
