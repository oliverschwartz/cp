class Solution {
public:

    int maximumLength(vector<int>& nums) {
        unordered_map<int,int> cnts; 
        for (auto n : nums) 
        { 
            ++cnts[n]; 
        }

        int best = (cnts[1] > 1) ? (cnts[1] % 2 == 0 ? cnts[1] - 1 : cnts[1]) : 1;
        unordered_set<int> visited; 
        visited.insert(1);

        for (const auto& [val, fq] : cnts)
        {
            if (visited.contains(val))
            {
                continue;
            }

            if (val > std::sqrt(1e9))
            {
                continue;
            }

            if (fq > 1)
            {
                int succ_cnt = 0; 
                int next = val * val; 
                auto it = cnts.find(next); 
                while (it != cnts.end())
                {
                    visited.insert(next);
                    ++succ_cnt; 

                    if (it->second < 2 || next > std::sqrt(1e9))
                    {
                        break;
                    }
                    
                    next = next * next; 
                    it = cnts.find(next);
                }

                best = std::max(best, 2 * succ_cnt + 1);
            }
        }

        return best;
    }

};
