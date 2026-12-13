#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int,int> p;
const int S = 4040;

int tree[S];
void init(){ memset(tree, 0, sizeof tree); }
void update(int x, int v){ for(x++; x<S; x+=x&-x) tree[x] += v; }
int query(int x){ int ret=0; for(x++; x; x-=x&-x) ret+=tree[x]; return ret; }
int query(int s, int e){ return s<=e ? query(e)-query(s-1) : 0; }

int n, m, l, k;
ll ans;
bool a[S][S];
short north[S][S], south[S][S], west[S][S], east[S][S];

void solve(int si, int sj){
    init();
    vector<p> range;
    for(int i=si, j=sj; i<=n && j<=m; i++, j++)
        range.emplace_back(i - min(north[i][j], west[i][j]) + 1, i);
    sort(range.begin(), range.end());
    int pv = 0;
    for(int i=si, j=sj; i<=n && j<=m; i++, j++){
        while(pv < (int)range.size() && range[pv].first <= i)
            update(range[pv++].second, 1);
        ans += query(i+l-1, i+min(south[i][j], east[i][j])-1);
    }
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> m >> l >> k;
    memset(a, 1, sizeof a);
    for(int i=0; i<k; i++){ int x,y; cin >> x >> y; a[x][y] = 0; }
    for(int i=1; i<=n; i++)
        for(int j=1; j<=m; j++) if(a[i][j]){
            north[i][j] = north[i-1][j] + 1;
            west[i][j] = west[i][j-1] + 1;
        }
    for(int i=n; i>=1; i--)
        for(int j=m; j>=1; j--) if(a[i][j]){
            south[i][j] = south[i+1][j] + 1;
            east[i][j] = east[i][j+1] + 1;
        }
    for(int i=1; i<=n; i++) solve(i, 1);
    for(int j=2; j<=m; j++) solve(1, j);
    cout << ans << '\n';
    return 0;
}
// Time: O(HW log(H+W)), Memory: O(HW)
