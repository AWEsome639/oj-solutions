#include <bits/stdc++.h>
using namespace std;
static char buf[1<<20];
static int fastread(){int x=0;int c;while((c=getchar())<'0'||c>'9'){if(c==EOF)return -1;}while(c>='0'&&c<='9'){x=x*10+(c-'0');c=getchar();}return x;}
int main(){int n=fastread(),k=fastread();if(n<0)return 0;int cnt=0;for(int i=0;i<n;i++){int t=fastread();if(t%k==0)cnt++;}printf("%d\n",cnt);return 0;}
