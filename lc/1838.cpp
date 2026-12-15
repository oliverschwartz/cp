class Solution {
public:
    int maxFrequency(vector<int>& nums, int k) {
        std::sort(nums.begin(), nums.end());
        int maxfq = 1; 
        long long incs = 0; 
        int l = 0; 
        int r = 0;

        // Two pointer approach: the pointers define the window of elements
        // that we want to increment to be equal to nums[r].
        // We track the total increment budget required. 
        while (r < static_cast<int>(nums.size()))
        {
            if (incs > k)
            {
                incs -= nums[r] - nums[l];
                ++l;
            }
            else
            {
                maxfq = std::max(maxfq, r - l + 1);

                ++r;
                if (r < nums.size())
                {
                    incs += (nums[r] - nums[r - 1]) * static_cast<long long>(r - l);
                }
            }
        }

        return maxfq;
    }
};
