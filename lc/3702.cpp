class Solution {
public:
    int longestSubsequence(vector<int>& nums) {
        bool non_zero = false; 
        int val = 0; 
        for (int n : nums)
        {
            val ^= n;
            non_zero |= (n > 0);
        }

        if (val == 0)
        {
            if (non_zero)
            {
                return nums.size() - 1;
            }
            return 0;
        }
        return nums.size();
    }
};
