#include <bits/stdc++.h>
using namespace std;
int tot=0,top=0,scc_cnt=0,vis[1000007],low[1000007],dfn[1000007],st[1000007],id[1000007],in[1000007],w[1000007],s,p;
int sum[1000007],dp[1000007],bar[1000007];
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
            sum[scc_cnt]+=w[x];
        } while(x!=nx);
    }
}
int main(){
    int n,m;
    cin >> n >> m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin >> u >> v;
        e[u].push_back(v);
    }
    for(int i=1;i<=n;i++){
        cin >> w[i];
    }
    cin >> s >> p;

    for(int i=1;i<=n;i++){
        if(!dfn[i]){
            tarjan(i);
        }
    }
    set<pair<int,int>> se;
    for(int i=1;i<=n;i++) {//缩点（重建图）
        for(int it:e[i]) {
            if(id[i]!=id[it] && !se.count({id[i],id[it]})){
                se.insert({id[i],id[it]});
                ng[id[i]].push_back(id[it]);
                in[id[it]]++;
            }
        }
    }
    for(int i=1;i<=p;i++){
        int bb;
        cin >> bb;
        bar[id[bb]]=1;
    }
    memset(dp,0xcf,sizeof(dp));
    dp[id[s]]=sum[id[s]];
    queue <int> q;
    for(int i=1;i<=scc_cnt;i++) {
        if(!in[i])q.push(i);
    }
    int ans=0;
    while(!q.empty()) {
        int u=q.front();
        q.pop();
        if(bar[u]&&dp[u]!=0xcfcfcfcf)
            ans=max(ans,dp[u]);
        for(int it:ng[u]) {
            if(dp[it]<dp[u]+sum[it]) {
                dp[it]=dp[u]+sum[it];
            }
            in[it]--;
            if(!in[it]) q.push(it);
        }
    }
    cout << ans;
}