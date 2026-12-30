#include <cstdio>
#include <algorithm>
using namespace std;
int a[500005];
int main(){
    static char s[500005];
    if(scanf("%s",s)!=1) return 0;
    int n=0; while(s[n]) n++; n++; // number of elements
    for(int i=0;i<n;i++) a[i]=0;
    for(int i=0;i+1<n;i++) if(s[i]=='<') a[i+1]=a[i]+1;
    for(int i=n-2;i>=0;i--) if(s[i]=='>') a[i]=max(a[i],a[i+1]+1);
    long long ans=0; for(int i=0;i<n;i++) ans+=a[i];
    printf("%lld\n",ans);
    return 0;
}
