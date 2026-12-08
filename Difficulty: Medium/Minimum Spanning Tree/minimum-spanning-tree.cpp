
class Solution {
public:
    int primMST(vector<vector<vector<int>>> &edges) {
        int V = edges.size();

        priority_queue<pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>> pq;

        pq.push({0, 0});

        vector<bool> visited(V, false);
        int sum = 0;

        while (!pq.empty()) {
            auto front = pq.top();
            pq.pop();

            int w = front.first;
            int node = front.second;

            if (visited[node]) continue;

            visited[node] = true;
            sum += w;

            for (auto it : edges[node]) {
                int adjnode = it[0];
                int wt = it[1];

                if (!visited[adjnode]) {
                    pq.push({wt, adjnode});
                }
            }
        }

        return sum;
    }
};
