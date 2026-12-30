#include <cstdio>
#include <string>
#include <iostream>
int main(){int N;scanf("%d",&N);std::string best="atcoder";long long total=0,mp=-1;std::string s;long long p;for(int i=0;i<N;i++){std::cin>>s>>p;total+=p;if(p>mp){mp=p;best=s;}}if(mp*2>total)printf("%s\n",best.c_str());else printf("atcoder\n");return 0;}
