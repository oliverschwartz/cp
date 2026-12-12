class Solution {
public:
    int removeCoveredIntervals(vector<vector<int>>& intervals) {
        std::sort(intervals.begin(), intervals.end(), [](const auto& i, const auto& j) {
            return i[0] != j[0] ? i[0] < j[0] : i[1] > j[1];
        });

        int maxr = -1; 
        int cnt = 0;

        for (const auto& i : intervals)
        {
            if (i[1] <= maxr)
            {
                ++cnt;
            }
            else
            {
                maxr = i[1];
            }
        }

        return intervals.size() - cnt;
    }
};
