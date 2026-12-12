class Solution {
public:
    int totalFruit(vector<int>& fruits) {
        
        unordered_map<int,int> cnt; 
        int l = 0, r = 0;
        ++cnt[fruits.front()];
        int best = 1;

        while (r < fruits.size())
        {
            if (cnt.size() <= 2)
            {
                best = std::max(best, r - l + 1);
            
                ++r; 
                if (r < fruits.size())
                {
                    ++cnt[fruits[r]];
                }
            }
            else
            {
                if (--cnt[fruits[l]] == 0)
                {
                    cnt.erase(fruits[l]);
                }
                ++l; 
            }
        }

        return best;
    }
};
