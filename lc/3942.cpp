class Solution {
public:
    int minOperations(vector<int>& nums) {
        const auto sz = nums.size();
        const auto it = std::min_element(nums.begin(), nums.end()); 
        const auto start = std::distance(nums.begin(), it);

        const int bef = nums[(start + sz - 1) % sz];
        const int aft = nums[(start + sz + 1) % sz];
        const bool incr = (bef >= aft);

        // Determine if elements form increasing/decreasing sequence.
        int prev = nums[start];
        for (auto i = 1; i < sz; ++i)
        {
            int offset = incr ? i : -i;
            int next = nums[(offset + start + sz) % sz];
            if (prev != next - 1)
            {
                return -1;
            }
            prev = next;
        }

        if (incr)
        {
            const int rot_left = start; 
            const int rot_right = 1 + (sz - start) + 1;
            return std::min(rot_left, rot_right);
        }
        else
        {
            const int rot_then_flip = (start + 1) + 1;
            const int new_start = sz - 1 - start; 
            const int flip_then_rot = 1 + new_start;
            return std::min(rot_then_flip, flip_then_rot);
        }
    }
};
