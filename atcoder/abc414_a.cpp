#include <bits/stdc++.h>
using namespace std;
int main(){int n,L,R;scanf("%d %d %d",&n,&L,&R);int c=0;for(int i=0;i<n;i++){int x,y;scanf("%d %d",&x,&y);if(x<=L&&R<=y)c++;}printf("%d\n",c);return 0;}
