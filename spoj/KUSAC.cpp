#include <cstdio>
static int gcd(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;printf("%d\n",m-gcd(n,m));return 0;}
