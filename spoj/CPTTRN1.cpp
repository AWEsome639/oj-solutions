#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){int l,c;scanf("%d %d",&l,&c);for(int i=1;i<=l;i++){for(int j=1;j<=c;j++)putchar(((i+j)%2==0)?'*':'.');putchar('\n');}if(t)putchar('\n');}return 0;}
