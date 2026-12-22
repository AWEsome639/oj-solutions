#include <bits/stdc++.h>
using namespace std;
static bool isp(long long x){if(x<2)return false;for(long long d=2;d*d<=x;d++)if(x%d==0)return false;return true;}
int main(){int L;if(scanf("%d",&L)!=1)return 0;while(L--){char s[256];long long n;if(scanf("%s %lld",s,&n)!=2)break;bool ok=false;for(char*c=s;*c;c++)if(isp((long long)(unsigned char)(*c)+n)){ok=true;break;}puts(ok?"YES":"NO");}return 0;}
