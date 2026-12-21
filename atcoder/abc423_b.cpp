#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);int first=-1,last=-1;for(int i=1;i<=N;i++){int l;scanf("%d",&l);if(l){if(first<0)first=i;last=i;}}if(first<0)printf("0\n");else printf("%d\n",last-first);return 0;}
