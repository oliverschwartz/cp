class Solution {
public:
    int singleNonDuplicate(vector<int>& nums) {
        
        int lo = 0; 
        int hi = nums.size() - 1;

        while (lo < hi)
        {
            int mid = lo + (hi - lo) / 2;

            const bool second = nums[mid] == nums[mid - 1];
            const bool first = nums[mid] == nums[mid + 1];
            if (!first && !second)
            {
                return nums[mid];
            }
            else if (mid % 2 == 0)
            {
                if (second)
                {
                    hi = mid - 2;
                }
                else
                {
                    lo = mid + 2;
                }
            }
            else
            {
                if (second)
                {
                    lo = mid + 1;
                }
                else
                {
                    hi = mid - 1;
                }
            }
        }
            
        return nums[lo]; 
    }
};
