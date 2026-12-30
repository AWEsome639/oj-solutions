#include <cstdio>
int g(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
int main(){int x;scanf("%d",&x);printf("%d\n",360/g(360,x));return 0;}
