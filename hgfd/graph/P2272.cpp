#include <bits/stdc++.h>
using namespace std;
int tot=0,top=0,scc_cnt=0,vis[1000007],low[1000007],dfn[1000007],st[1000007],id[1000007],in[1000007];
int sum[1000007],dp[1000007],cnt[1000007];
vector <int> e[1000007],ng[1000007];
void tarjan(int nx){
    low[nx]=dfn[nx]=++tot;
    st[top++]=nx;
    vis[nx]=1;
    for(auto it:e[nx]){
        if(!dfn[it]){
            tarjan(it);
            low[nx]=min(low[nx],low[it]);
        }else if(vis[it]){
            low[nx]=min(low[nx],dfn[it]);
        }
    }
    if(dfn[nx]==low[nx]) {//求scc
        scc_cnt++;
        int x;
        do{
            x=st[--top];
            vis[x]=0;//弹出stack
            id[x]=scc_cnt;
            sum[scc_cnt]++;
        } while(x!=nx);
    }
}
int main(){
    int n,m,mod;
    cin >> n >> m >> mod;
    for(int i=1;i<=m;i++){
        int u,v;
        cin >> u >> v;
        e[u].push_back(v);
    }
    for(int i=1;i<=n;i++){
        if(!dfn[i]){
            tarjan(i);
        }
    }
    set<pair<int,int>> s;
    for(int i=1;i<=n;i++) {//缩点（重建图）
        for(int it:e[i]) {
            if(id[i]!=id[it] && !s.count({id[i],id[it]})){
                s.insert({id[i],id[it]});
                ng[id[i]].push_back(id[it]);
                in[id[it]]++;
            }
        }
    }
    queue <int> q;
    for(int i=1;i<=scc_cnt;i++) {
        dp[i]=sum[i];
        cnt[i]=1;
        if(!in[i])q.push(i);
    }
    while (!q.empty()) {
        int u=q.front();
        q.pop();
        for(int it:ng[u]) {
            if (dp[u]+sum[it]>dp[it]) {
                dp[it]=dp[u]+sum[it];
                cnt[it]=cnt[u];
            }else if(dp[u]+sum[it]==dp[it]){
                cnt[it]=(cnt[it]+cnt[u])%mod;
            }
            in[it]--;
            if(in[it]==0)q.push(it);
        }
    }
    int mx=0;
    for (int i=1;i<=scc_cnt;i++) mx=max(mx,dp[i]);

    long long ans=0;
    for (int i=1;i<=scc_cnt;i++)
        if(dp[i]==mx) ans=(ans+cnt[i])%mod;

    cout << mx << "\n" << ans%mod << "\n";

}