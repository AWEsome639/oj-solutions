#include <bits/stdc++.h>
using namespace std;
int mgg(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
int main(){int n;if(scanf("%d",&n)!=1)return 0;for(int a=(n-1)/2;a>=1;a--){int b=n-a;if(mgg(a,b)==1){printf("%d %d\n",a,b);return 0;}}return 0;}
