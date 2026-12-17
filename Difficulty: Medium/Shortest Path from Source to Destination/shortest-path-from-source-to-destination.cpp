class Solution {
public:
    vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest) {

        int V = adj.size();

        vector<int> dist(V + 1, INT_MAX);

        priority_queue<pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>> pq;

        dist[src] = 0;
        pq.push({0, src});

        // Step 1: Dijkstra from source
        while(!pq.empty()) {

            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if(d > dist[u]) continue;

            for(auto it : adj[u-1]) {

                int v = it[0];
                int wt = it[1];

                if(d + wt < dist[v]) {
                    dist[v] = d + wt;
                    pq.push({dist[v], v});
                }
            }
        }

        if(dist[dest] == INT_MAX) return {-1};

        // Step 2: Build shortest path graph
        vector<vector<int>> graph(V + 1);
        vector<vector<int>> rev(V + 1);

        for(int u = 1; u <= V; u++) {

            for(auto it : adj[u-1]) {

                int v = it[0];
                int wt = it[1];

                if(dist[u] + wt == dist[v]) {
                    graph[u].push_back(v);
                    rev[v].push_back(u);
                }
            }

            sort(graph[u].begin(), graph[u].end());
        }

        // Step 3: Find nodes which can reach destination
        vector<int> vis(V + 1, 0);
        queue<int> q;

        q.push(dest);
        vis[dest] = 1;

        while(!q.empty()) {

            int u = q.front();
            q.pop();

            for(int v : rev[u]) {

                if(!vis[v]) {
                    vis[v] = 1;
                    q.push(v);
                }
            }
        }

        // Step 4: Greedy path construction
        vector<int> ans;
        int u = src;

        ans.push_back(u);

        while(u != dest) {

            for(int v : graph[u]) {

                if(vis[v]) {
                    u = v;
                    ans.push_back(u);
                    break;
                }
            }
        }

        return ans;
    }
};