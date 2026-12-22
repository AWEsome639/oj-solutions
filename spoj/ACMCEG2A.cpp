#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){char xs[32];int n;if(scanf("%s %d",xs,&n)!=2)break;string s(xs);for(int i=0;i<n;i++)next_permutation(s.begin(),s.end());printf("%s\n",s.c_str());}return 0;}
