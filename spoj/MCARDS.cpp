#include <bits/stdc++.h>
using namespace std;
int main(){
    int C,N;
    if(scanf("%d %d",&C,&N)!=2) return 0;
    int total=C*N;
    vector<pair<int,int>> cards(total);
    for(int i=0;i<total;i++) scanf("%d %d",&cards[i].first,&cards[i].second);
    vector<int> perm(C);
    iota(perm.begin(),perm.end(),0);
    int best=0;
    do{
        vector<int> seq(total);
        for(int i=0;i<total;i++){
            int c=cards[i].first-1, v=cards[i].second-1;
            seq[i]=perm[c]*N+v;
        }
        vector<int> tails;
        for(int x: seq){
            auto it=lower_bound(tails.begin(),tails.end(),x);
            if(it==tails.end()) tails.push_back(x);
            else *it=x;
        }
        best=max(best,(int)tails.size());
    } while(next_permutation(perm.begin(),perm.end()));
    printf("%d\n", total-best);
    return 0;
}
