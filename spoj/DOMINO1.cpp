#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    char buf[128];
    long long sb=0, sc=0;
    vector<int> bc, cb;
    for(int i=0;i<N;i++){
        scanf("%s",buf);
        int len=(int)strlen(buf);
        char f=buf[0], l=buf[len-1];
        if(f=='B'&&l=='B') sb+=len;
        else if(f=='C'&&l=='C') sc+=len;
        else if(f=='B'&&l=='C') bc.push_back(len);
        else cb.push_back(len);
    }
    long long ans=0;
    if(bc.empty() && cb.empty()) ans = max(sb,sc);
    else {
        int x=(int)bc.size(), y=(int)cb.size();
        sort(bc.begin(),bc.end()); sort(cb.begin(),cb.end());
        long long sum=0;
        int dropB = 0, dropC = 0;
        if(x>y+1) dropB = x-(y+1);
        if(y>x+1) dropC = y-(x+1);
        for(size_t i=dropB;i<bc.size();i++) sum+=bc[i];
        for(size_t i=dropC;i<cb.size();i++) sum+=cb[i];
        ans = sb+sc+sum;
    }
    printf("%lld\n", ans);
    return 0;
}
