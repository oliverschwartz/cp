class Solution {
public:
    vector<int> maxDepthAfterSplit(string seq) 
    {
        vector<int> ret; 
        ret.reserve(seq.size());

        int dep = 0; 
        for (const char ch : seq)
        {
            if (ch == '(')
            {
                ret.push_back(dep % 2);
                ++dep;
            }
            else
            {
                --dep;
                ret.push_back(dep % 2);
            }
        }

        return ret;
    }
};
