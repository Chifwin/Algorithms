#include "template.cpp"

/* draft */

template<int siz>
struct SQueue{
    int q[siz], st = 0, end = 0;
    bool empty(){ return st >= end; }
    void pop(){ st++; }
    int front(){ return q[st]; }
    void push(int x){ q[end++] = x; }
    void clear(){ st = end = 0;}
};

struct Dinic {
    struct FlowEdge {
        int v, u;
        ll cap, flow = 0;
        FlowEdge(int v, int u, ll cap) : v(v), u(u), cap(cap) {}
        FlowEdge(){}
    };
    FlowEdge edges[MAXN*3];
    vector<int> adj[MAXN];
    int n, m = 0;
    int s, t;
    int level[MAXN], ptr[MAXN];
    SQueue<MAXN> q;
    void init(int _n, int _s, int _t) {
        n = _n, s = _s, t = _t;
        m = 0;
        fi(n) adj[i].clear();
    }
    void add_edge(int v, int u, ll cap) {
        edges[m] = FlowEdge(v, u, cap);
        edges[m+1] = FlowEdge(u, v, 0);
        adj[v].push_back(m);
        adj[u].push_back(m + 1);
        m += 2;
    }
    bool bfs() {
        while (!q.empty()) {
            int v = q.front();
            if (v == t) break;
            q.pop();
            for (int id : adj[v]) {
                if (edges[id].cap == edges[id].flow) continue;
                if (level[edges[id].u] >= level[s]) continue;
                level[edges[id].u] = level[v] + 1;
                q.push(edges[id].u);
            }
        }
        return level[t] >= level[s];
    }
    ll dfs(int v, ll pushed) {
        if (pushed == 0) return 0;
        if (v == t) return pushed;
        for (int& cid = ptr[v]; cid < (int)adj[v].size(); cid++) {
            int id = adj[v][cid];
            int u = edges[id].u;
            if (level[v] + 1 != level[u]) continue;
            ll tr = dfs(u, min(pushed, edges[id].cap - edges[id].flow));
            if (tr == 0) continue;
            edges[id].flow += tr;
            edges[id ^ 1].flow -= tr;
            return tr;
        }
        return 0;
    }
    ll flow() {
        ll f = 0;
        while (1) {
            level[s] += n+5;
            q.clear();
            q.push(s);
            if (!bfs()) break;
            fill(ptr, ptr+n, 0);
            while (ll pushed = dfs(s, INF)) f += pushed;
        }
        return f;
    }
} flow;

template<int MAXN>
struct MCMF{
    int n;
    ll cost[MAXN][MAXN], cap[MAXN][MAXN];
    ll d[MAXN], pot[MAXN], par[MAXN];
    char used[MAXN];
    void init(int _n){
        n = _n;
        fi(n) fj(n) cost[i][j] = cap[i][j] = 0;
        fill(pot, pot+n, 0);
    }
    void add_edge(int from, int to, ll _cost, ll _cap){
        cost[from][to] =  _cost, cap[from][to] = _cap;
        cost[to][from] = -_cost, cap[to][from] =    0;
    }
    bool dijkstra(int s, int t) {
        fill(used, used+n, 0);
        fill(d, d+n, INF);
        d[s] = 0;
        min_pq<pll> pq;
        pq.push({0, s});
        while(pq.size()) {
            int v = pq.top().s;
            pq.pop();
            if (used[v]) continue;
            used[v] = 1;
            fi(n){
                int w = cost[v][i] + pot[v] - pot[i];
                if (!used[i] && cap[v][i] > 0 && mineq(d[i], d[v] + w)) {
                    par[i] = v;
                    pq.push({d[i], i});
                }
            }
        }
        return d[t] < INF;
    }
    pll mincost_maxflow(int s, int t) {
        ll c = 0, flow = 0;
        while(dijkstra(s, t)) {
            fi(n) if (d[i] != INF) pot[i] += d[i];
            ll delta = INF;
            for (int v = t; v != s; v = par[v]) mineq(delta, cap[par[v]][v]);
            for (int v = t; v != s; v = par[v]) {
                cap[par[v]][v] -= delta;
                cap[v][par[v]] += delta;
                c += cost[par[v]][v]*delta;
            }
            flow += delta;
        }
        return {c, flow};
    }
};