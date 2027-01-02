#include <bits/stdc++.h>
using namespace std;
int main(){int n;scanf("%d",&n);int s=0;
for(int i=0;i<n;i++){int x;scanf("%d",&x);s+=x;}
printf("%d\n",s%100);}
