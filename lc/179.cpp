class Solution {
public:
    
    constexpr int num_digits(long long x)
    {
        int cnt = 0; 
        while (x)
        {
            ++cnt; 
            x = x / 10;
        }
        return cnt;
    }

    string largestNumber(vector<int>& nums) {
        
        auto cmp = [this](int x, int y) {
            if (x == 0 || y == 0)
            {
                return x == 0 ? false : true;
            }

            uint64_t xy = static_cast<uint64_t>(x * std::pow(10, num_digits(y))) + y; 
            uint64_t yx = static_cast<uint64_t>(y * std::pow(10, num_digits(x))) + x; 
            const int digs = num_digits(xy);
            for (auto i = 0; i < digs; ++i)
            {
                int xd = (xy / static_cast<uint64_t>(std::pow(10, digs - i - 1))) % 10;
                int yd = (yx / static_cast<uint64_t>(std::pow(10, digs - i - 1))) % 10;
                if (xd != yd)
                {
                    return xd > yd;
                }
            }
            return false;
        };

        std::sort(nums.begin(), nums.end(), cmp);
        if (nums.front() == 0)
        {
            return "0";
        }

        std::string ret; 
        ret.reserve(nums.size() * 8);

        for (int n : nums)
        {
            ret.append(std::to_string(n));
        }

        return ret;
    }
};
