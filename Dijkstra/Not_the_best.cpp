#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = 1e18;

struct Node {
    int v;
    ll w;
    Node(int _v, ll _w) : v(_v), w(_w) {}
};

struct State {
    int u;
    ll d;
    State(int _u, ll _d) : u(_u), d(_d) {}
    bool operator<(const State &other) const {
        return d > other.d;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    cin >> T;

    for (int tc = 1; tc <= T; tc++) {
        int N, R;
        cin >> N >> R;

        vector<vector<Node>> g(N+1);

        for (int i = 0; i < R; i++) {
            int u, v;
            ll w;
            cin >> u >> v >> w;
            g[u].push_back(Node(v, w));
            g[v].push_back(Node(u, w));
        }

        vector<ll> dist1(N+1, INF);
        vector<ll> dist2(N+1, INF);

        priority_queue<State> pq;

        dist1[1] = 0;
        pq.push(State(1, 0));

        while (!pq.empty()) {
            State t = pq.top();
            pq.pop();

            int u = t.u;
            ll d = t.d;

            if (d > dist2[u]) continue;

            for (auto &edge : g[u]) {
                int v = edge.v;
                ll w = edge.w;
                ll nd = d + w;

                if (nd < dist1[v]) {
                    dist2[v] = dist1[v];
                    dist1[v] = nd;
                    pq.push(State(v, nd));
                }
                else if (nd > dist1[v] && nd < dist2[v]) {
                    dist2[v] = nd;
                    pq.push(State(v, nd));
                }
            }
        }

        cout << "Case " << tc << ": " << dist2[N] << "\n";
    }
}


