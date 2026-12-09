#include <bits/stdc++.h>
using namespace std;
struct ed{
    int to,val;
};
vector <ed> e[1000007];
int dis[1000007],dp[1000007];
int n,t,ans=0,mx=0;
void dfs(int nx,int fa){
    for(auto it:e[nx]){
        if(it.to==fa) continue;
        dp[it.to]=it.val;
        dfs(it.to,nx);
        dis[nx]=max(dis[nx],dis[it.to]+it.val);
    }
    if(dis[nx]+dp[nx]>=t){
        ans++;
        dis[nx]=0;
    }
}
int main(){
    cin >> n;
    for(int i=1;i<=n;i++){
        int k;
        cin >> k;
        for(int j=1;j<=k;j++){
            int v,w;
            cin >> v >> w;
            e[i].push_back({v,w});
            mx=max(mx,w);
        }
    }
    cin >> t;
    if(mx>=t){
        cout << "No solution.";
        return 0;
    }
    dfs(1,0);
    cout << ans;
}