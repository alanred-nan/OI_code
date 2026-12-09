#include <bits/stdc++.h>
using namespace std;
int tot=0,top=0,scc_cnt=0,vis[1000007],st[1000007],low[1000007],dfn[1000007],id[1000007],w[1000007],v[1000007],in[1000007];
int sumw[1000007],sumv[1000007],dp[1007][1007];
vector <int> e[1000007],ng[1000007];
int n,m;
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
            sumw[scc_cnt]+=w[x];
            sumv[scc_cnt]+=v[x];
        } while(x!=nx);
    }
}
void dfs(int nx,int fa){
    for(int j=sumw[nx];j<=m;j++){//选取当前点的初始化
        dp[nx][j]=sumv[nx];
    }
    for(auto it:ng[nx]){
        if(it==fa) continue;
        dfs(it,nx);
        for(int j=m;j>=sumw[nx];j--){
            for(int k=0;k<=j-sumw[nx];k++){
                dp[nx][j]=max(dp[nx][j],dp[nx][j-k]+dp[it][k]);
            }
        }
    }
}
int main(){
    cin >> n >> m;
    for(int i=1;i<=n;i++) cin >> w[i];
    for(int i=1;i<=n;i++) cin >> v[i];
    for(int i=1;i<=n;i++){
        int d;
        cin >> d;
        e[d].push_back(i);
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
    for(int i=1;i<=scc_cnt;i++){
        if(in[i]==0){
            ng[0].push_back(i);
        }
    }
    sumw[0]=sumv[0]=0;
    dfs(0,0);
    cout << dp[0][m];
    return 0;
}