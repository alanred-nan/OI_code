#include <bits/stdc++.h>
using namespace std;
struct f{
    double v,s;
}a[1000007];
double sum1=0,sum2=0,v1=0,v2=0,ans=0;
bool cmp(f x,f y){
    return x.s < y.s;
}
vector <f> opt1,opt2;
int main(){
    int n,t;
    cin >> n >> t;
    for(int i=1;i<=n;i++){
        double v,s;
        cin >> v >> s;
        if(t==s){
            ans+=v;
        }else if(s>t){
            sum1+=v*(s-t);
            v1+=v;
            opt1.push_back({v,s-t});
        }else if(s<t){
            sum2+=v*(t-s);
            v2+=v;
            opt2.push_back({v,t-s});
        }
    }
    if(sum1==0&&sum2==0);
    else if(sum1>sum2){
        ans+=v2;//取所有负option
        double ret=0;
        sort(opt1.begin(),opt1.end(),cmp);
        for(auto it:opt1){
            if(ret+it.v*it.s<=sum2){//凑sum1->sum2
                ans+=it.v;
                ret+=it.v*it.s;
            }else{
                ans+=(sum2-ret)/it.s;
                break;//同line53
            }
        }
    }else if(sum1<sum2){
        ans+=v1;
        double ret=0;
        sort(opt2.begin(),opt2.end(),cmp);
        for(auto it:opt2){
            if(ret+it.v*it.s<=sum1){//凑sum2->sum1
                ans+=it.v;
                ret+=it.v*it.s;
            }else{
                ans+=(sum1-ret)/it.s;
                break;//凑完了
            }
        }
    }else{
        ans+=v1+v2;
    }
    cout << fixed<<setprecision(3) << ans;
}
