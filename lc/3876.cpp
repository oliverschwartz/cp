class Solution {
public:
    bool uniformArray(vector<int>& nums1) {
        int min_odd = std::numeric_limits<int>::max();
        for (int n : nums1)
        {
            if (n % 2 == 1)
            {
                min_odd = std::min(min_odd, n);
            }
        }
        
        bool made_even = true; 
        bool made_odd = true;
        for (int n : nums1)
        {
            if (min_odd >= n)
            {
                if (n % 2 == 1)
                {
                    made_even = false;
                }
                else
                {
                    made_odd = false;
                }
            }
        }

        return made_even || made_odd;
    }
};
