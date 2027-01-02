#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;int mask=N-1;string s;
for(int b=9;b>=0;b--)s+=((mask>>b)&1)?'7':'4';printf("%s\n",s.c_str());return 0;}
