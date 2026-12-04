class Solution {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        auto sz = nums.size();
        switch (sz)
        {
            case 1: return 1;
            case 2: return 2; 
            case 3: return 4; 
            default: 
                // bit_width(1100b) == 4, so powof2 would be 16
                int powof2 = 1u << std::bit_width(sz);
                return (powof2 - 1 
                    /* can make all values in [1,2^k - 1] */ 
                    + 1); /* can make zero from 1 ^ 2 ^ 3 */
        }
    }
};
