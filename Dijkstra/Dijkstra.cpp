#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<pair<int,int>>> g(n+1);

    for(int i=0;i<m;i++){
        int a,b,w;
        cin >> a >> b >> w;
        g[a].push_back({b,w});
        g[b].push_back({a,w});
    }

    const long long BIG = 1e15;
    vector<long long> dist(n+1, BIG);
    vector<int> par(n+1, -1);

    priority_queue<pair<long long,int>,
        vector<pair<long long,int>>,
        greater<pair<long long,int>>> pq;

    dist[1] = 0;
    pq.push({0,1});

    while(!pq.empty()){
        long long d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if(d != dist[u]) continue;

        for(auto e : g[u]){
            int v = e.first;
            int w = e.second;

            if(dist[u] + w < dist[v]){
                dist[v] = dist[u] + w;
                par[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if(dist[n] == BIG){
        cout << -1;
        return 0;
    }
    vector<int> path;
    for(int x = n; x != -1; x = par[x])
        path.push_back(x);

    reverse(path.begin(), path.end());

    for(int x : path) cout << x << " ";
}
