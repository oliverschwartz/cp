class Solution {
public:
    vector<int> remainingMethods(int n, int k, vector<vector<int>>& invocations) {
        vector<vector<int>> adj(n, vector<int>{});
        for (const auto& inv : invocations)
        {
            adj[inv[0]].push_back(inv[1]);
        }

        // dfs from k
        vector<bool> suspicious(n, false);
        suspicious[k] = true;
        vector<int> stack { k };
        while (!stack.empty())
        {
            const int top = stack.back(); 
            stack.pop_back();
            for (int nbor : adj[top])
            {
                if (!suspicious[nbor])
                {
                    suspicious[nbor] = true;
                    stack.push_back(nbor);
                }
            }
        }

        // Check for edges from non-suspicious to suspicious.
        for (int i = 0; i < n; ++i)
        {
            if (!suspicious[i])
            {
                for (int nbor : adj[i])
                {
                    if (suspicious[nbor])
                    {
                        vector<int> ret;
                        ret.reserve(n);
                        for (int i = 0; i < n; ++i)
                        {
                            ret.push_back(i);
                        }
                        return ret;
                    }
                }
            }
        }
                        
        vector<int> ret;
        ret.reserve(n);
        for (int i = 0; i < n; ++i)
        {
            if (!suspicious[i])
            {
                ret.push_back(i);
            }
        }
        return ret;
    }
};
