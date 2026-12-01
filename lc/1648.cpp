class Solution {
public:
    
    static constexpr int MOD = 1'000'000'007;
    
    inline int _compute_rev(int colors, long px, long next_px)
    {
        const long long sum = px * (px + 1) / 2 - next_px * (next_px + 1) / 2;
        return (sum * colors) % MOD;
    }

    int maxProfit(vector<int>& inv, int orders) {
        
        std::sort(inv.rbegin(), inv.rend());
        int rev = 0;

        for (int i = 0; i < inv.size(); ++i)
        {
            const long long next_val = (i + 1 == inv.size() ? 0 : inv[i + 1]);
            const long long colors = i + 1;
            const long long can_fill = colors * (inv[i] - next_val);
            if (orders < can_fill)
            {
                int full_price_levels = orders / colors; 
                rev = (rev + _compute_rev(colors, inv[i], inv[i] - full_price_levels)) % MOD;

                orders -= full_price_levels * colors; 
                rev = (rev + 1LL * orders * (inv[i] - full_price_levels)) % MOD;
                
                orders = 0;
                break;
            }
            else
            {
                orders -= can_fill;
                rev += _compute_rev(colors, inv[i], next_val);
                rev = rev % MOD;
            }
        }

        return rev;
    }
};
