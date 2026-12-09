
class Solution {
  public:
    int findMinCycle(vector<vector<vector<int>>>& adj) {

        int V = adj.size();
        int ans = INT_MAX;

        for(int u = 0; u < V; u++) {
            for(auto edge : adj[u]) {

                int v = edge[0];
                int w = edge[1];

                if(u > v) continue;

                vector<int> dist(V, INT_MAX);

                priority_queue<
                    pair<int,int>,
                    vector<pair<int,int>>,
                    greater<pair<int,int>>
                > pq;

                dist[u] = 0;
                pq.push({0, u});

                while(!pq.empty()) {

                    auto p = pq.top();
                    pq.pop();

                    int d = p.first;
                    int node = p.second;

                    if(d > dist[node]) continue;

                    for(auto it : adj[node]) {

                        int next = it[0];
                        int wt = it[1];

                        // Ignore selected edge
                        if((node == u && next == v && wt == w) ||
                           (node == v && next == u && wt == w))
                            continue;

                        if(dist[node] + wt < dist[next]) {
                            dist[next] = dist[node] + wt;
                            pq.push({dist[next], next});
                        }
                    }
                }

                if(dist[v] != INT_MAX) {
                    ans = min(ans, dist[v] + w);
                }
            }
        }

        return ans;
    }
};
