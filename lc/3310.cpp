class Solution {
public:
    vector<int> remainingMethods(int n, int k, vector<vector<int>>& invocations) {
        vector<vector<int>> adj(n, vector<int>{});
        for (const auto& inv : invocations)
        {
            adj[inv[0]].push_back(inv[1]);
        }

        // dfs from k
        vector<bool> reachable(n, false);
        reachable[k] = true;
        vector<int> stack { k };
        while (!stack.empty())
        {
            const int top = stack.back(); 
            stack.pop_back();
            for (int nbor : adj[top])
            {
                if (!reachable[nbor])
                {
                    reachable[nbor] = true;
                    stack.push_back(nbor);
                }
            }
        }

        vector<int> visited(n, false);
        for (int i = 0; i < n; ++i)
        {
            if (reachable[i] || visited[i]) { continue; }

            // dfs from nodes not in reachable set from k
            vector<int> st { i };
            while (!st.empty())
            {
                const int top = st.back(); 
                st.pop_back();
                for (int nbor : adj[top])
                {
                    if (reachable[nbor])
                    {
                        // cannot remove any nodes from graph
                        vector<int> ret;
                        ret.reserve(n);
                        for (int i = 0; i < n; ++i)
                        {
                            ret.push_back(i);
                        }
                        return ret;
                    }
                    else if (!visited[nbor])
                    {
                        visited[nbor] = true;
                        st.push_back(nbor);
                    }
                }
            }
        }

        vector<int> ret;
        ret.reserve(n);
        for (int i = 0; i < n; ++i)
        {
            if (!reachable[i])
            {
                ret.push_back(i);
            }
        }
        return ret;
    }
};
