#include <bits/stdc++.h>
using namespace std;

vector<int> even_radii(const string &s){
    int n=s.size();
    vector<int> d2(n,0);
    int l=0,r=-1;
    for(int c=0;c<n;c++){
        int rad=0;
        if(c<=r){
            int mir=l+r-c+1;
            rad=min(d2[mir], r-c+1);
        }
        while(c-rad-1>=0 && c+rad<n && s[c-rad-1]==s[c+rad]) rad++;
        d2[c]=rad;
        if(c+rad-1>r){ l=c-rad; r=c+rad-1; }
    }
    return d2;
}

int max_left_reach(const string &s){
    vector<int> d2=even_radii(s);
    int reach=0, n=s.size();
    for(int c=1;c<n;c++)
        if(c-d2[c]<=reach) reach=c;
    return reach;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    string s; cin >> s;
    int L=max_left_reach(s);
    string rem=s.substr(L);
    reverse(rem.begin(),rem.end());
    int R=max_left_reach(rem);
    cout << rem.size()-R << "\n";
    return 0;
}
// Time: O(n), Memory: O(n)
