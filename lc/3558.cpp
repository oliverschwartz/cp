class Solution {
public:
    constexpr unsigned long long fact(unsigned long long n)
    {
        if (n <= 1) 
        {
            return 1;
        }
        return n * fact(n - 1);
    }

    int assignEdgeWeights(vector<vector<int>>& edges) {
        const int n = edges.size() + 1;
        vector<vector<int>> adj(n + 1, vector<int>{}); 
        for (const auto& e : edges)
        {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        struct elem { int node; int depth; };
        vector<elem> stack; 
        stack.push_back(elem{.node=1, .depth=0});
        vector<bool> visited(n + 1, false);
        visited[1] = true;
        int max_dep = 0;

        while (!stack.empty())
        {
            const int top = stack.back().node;
            const int dep = stack.back().depth;
            stack.pop_back();
            for (int nbor : adj[top])
            {
                if (!visited[nbor])
                {
                    visited[nbor] = true;
                    stack.push_back(elem{.node=nbor, .depth=dep+1});
                    max_dep = std::max(max_dep, dep + 1);
                }
            }
        }

        // For depth n, there are 2^n assignments. 
        // Any even assignment can be mapped uniquely to an odd assignment by flipping the
        // first element, so there is a bijection from even to odd, so there are 2^(n-1) odd assignments.
        long long sum = 0;
        long long term = 1;
        for (int exp = 0; exp <= max_dep - 2; ++exp)
        {
            sum = (sum + term) % 1'000'000'007;
            term = (term * 2) % 1'000'000'007;
        }

        return sum + 1;
    }
};
