#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);string s;bool too=false;for(int i=0;i<N;i++){char c[4];long long l;scanf("%s %lld",c,&l);if(!too){if((long long)s.size()+l>100){too=true;}else{s+=string((size_t)l,c[0]);}}}if(too)printf("Too Long\n");else printf("%s\n",s.c_str());return 0;}
