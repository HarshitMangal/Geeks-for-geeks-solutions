class Solution {
    public boolean isCyclic(ArrayList<ArrayList<Integer>> adj) {
        int[] indegree = new int[adj.size()];
                for (var neighbors : adj) {
                    for (int neighbor : neighbors) {
                        indegree[neighbor]++;
                    }
                }

                var ready = new ArrayDeque<Integer>();
                for (int vertex = 0; vertex < indegree.length; vertex++) {
                    if (indegree[vertex] == 0) {
                        ready.add(vertex);
                    }
                }

                int processed = 0;
                while (!ready.isEmpty()) {
                    int vertex = ready.remove();
                    processed++;
                    for (int neighbor : adj.get(vertex)) {
                        indegree[neighbor]--;
                        if (indegree[neighbor] == 0) {
                            ready.add(neighbor);
                        }
                    }
                }

                return processed < adj.size();

    }
}