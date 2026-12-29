constexpr int V=22, E=V*(V-1)/2;
using int2=pair<int, int>;
using u8=uint8_t;
int2 sId[V]; 
u8 P[V]; // j->sorted places 0 ... n-1
unsigned adj[V];// adjacency masks 
u8 deg[V];
unsigned deg0;// mask for v with deg 0

int dp[1<<V];
class Solution {
public:
    inline static void reset(int n){
        deg0=(1<<n)-1;
        memset(adj, 0, sizeof(unsigned)*n);
        memset(deg, 0, sizeof(u8)*n);
        memset(dp, -1, sizeof(int)* (1<<n));
    }

    static int f(unsigned mask, unsigned curDeg0, int pos){
        if (!curDeg0) return 0;
        if (dp[mask]!=-1) return dp[mask];
        int best=0;
        for(unsigned rem=curDeg0 ; rem; rem&=(rem-1)){
            const u8 u=__builtin_ctz(rem);
            unsigned nxtDeg0=curDeg0^(1<<u);
            for (auto m=adj[u]; m; m&=(m-1)){
                const u8 v=__builtin_ctz(m);
                if (--deg[v]==0) nxtDeg0|=(1<<v);
            }
            best=max(best, pos*sId[u].first+f(mask|(1<<u), nxtDeg0, pos+1));
            // backtracking
            for (auto m=adj[u]; m; m&=(m-1)) {
                const u8 v=__builtin_ctz(m);
                deg[v]++;
            }
        }
        return dp[mask]=best;
    }
    static int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        reset(n);
        
        for(int i=0; i<n; i++)
            sId[i]={score[i], i};
        sort(sId, sId+n);
        for(int i=0; i<n; i++){
            const u8 j=sId[i].second;
            P[j]=i;
        }
        bool ez=1;
        for(auto& e : edges){
            const int Pu=P[e[0]], Pv=P[e[1]];
            ez &= (Pu<Pv); // Greedy can not apply for Pu>Pv
            adj[Pu]|=(1<<Pv);
            deg[Pv]++;
            deg0&=~(1<<Pv); //  remove Pv from deg0
        }
        if (ez){// Greedy can apply for this case
            int sum=0;
            for(int i=0; i<n; i++) sum+=(i+1)*sId[i].first;
            return sum;
        }
        
        return f(0, deg0, 1);
    }
};