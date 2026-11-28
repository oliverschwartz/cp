class Solution {
    unordered_map<int, int> memo;
    unordered_map<int,int> cnts; 

public:
    int maximumLength(vector<int>& nums) {
        for (auto n : nums) 
        { 
            ++cnts[n]; 
        }
        int best = 1;
        for (const auto[k, _] : cnts)
        {
            best = std::max(best, max_path_len(k));
        }
        return best;
    }

    int max_path_len(int start)
    {
        if (start == 1)
        {
            const int fq = cnts.find(1)->second;
            return fq % 2 == 0 ? fq - 1 : fq;
        }
        if (memo.find(start) != memo.end())
        {
            return memo[start];
        }

        int best = 1;
        long long sq = start * static_cast<long long>(start);
        if (sq > 1e9)
        {
            return best;
        }

        const bool sq_found = cnts.find(sq) != cnts.end();
        const bool enough = cnts.find(start)->second > 1;
        if (sq_found && enough)
        {
            best = std::max(3, 2 + max_path_len(start * start));
        }
        memo[start] = best;
        return best;
    }
};
