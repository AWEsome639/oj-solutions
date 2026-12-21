#include <bits/stdc++.h>
using namespace std;
int main(){int t;scanf("%d",&t);while(t--){int n,x,y;scanf("%d %d %d",&n,&x,&y);bool first=true;for(int i=2;i<n;i++){if(i%x==0&&i%y!=0){if(!first)printf(" ");printf("%d",i);first=false;}}printf("\n");}return 0;}
