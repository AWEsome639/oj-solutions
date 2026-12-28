#include <bits/stdc++.h>
using namespace std;
int a[1200],la;
void mul(int d){long long c=0;for(int i=0;i<la;i++){long long x=1LL*a[i]*d+c;a[i]=x%1000000000;c=x/1000000000;}while(c){a[la++]=c%1000000000;c/=1000000000;}}
void gen(const string&s){memset(a,0,sizeof a);la=1;a[0]=1;for(char c:s)if(c>'0'&&c<='9')mul(c-'0');}
int main(){int T;scanf("%d",&T);while(T--){char s[10005];scanf("%s",s);gen(s);while(la>1||a[0]>9){string t=to_string(a[la-1]);char b[12];for(int i=la-2;i>=0;i--){sprintf(b,"%09d",a[i]);t+=b;}gen(t);}printf("%d\n",a[0]);}return 0;}
