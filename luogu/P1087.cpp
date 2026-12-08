#include <cstdio>
#include <cstring>
static char s[5000];
static void build(int l,int r){if(l==r){putchar(s[l]=='0'?'B':'I');return;}
 int mid=(l+r)/2;build(l,mid);build(mid+1,r);
 bool z=false,o=false;for(int i=l;i<=r;i++){if(s[i]=='0')z=true;else o=true;}
 putchar(z&&o?'F':(z?'B':'I'));}
int main(){int n;if(scanf("%d",&n)!=1)return 0;if(scanf("%s",s)!=1)return 0;
int len=1<<n;build(0,len-1);putchar('\n');return 0;}
