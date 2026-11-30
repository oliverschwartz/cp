class Solution {
public:
    string smallestSubsequence(string s) {
        std::array<std::deque<int>, 26> indices {}; 
        std::array<bool, 26> to_add {};
        int uniq = 0;
        for (int i = 0; i < s.size(); ++i)
        {
            indices[s[i] - 'a'].push_back(i);
            if (!to_add[s[i] - 'a']) 
            {
                to_add[s[i] - 'a'] = true;
                ++uniq ;
            }
        }

        int last_index = -1;
        std::string ret; 
        while (ret.size() < uniq)
        {
            for (char ch = 0; ch < 26; ++ch)
            {
                if (to_add[ch])
                {
                    while (indices[ch].front() < last_index)
                    {
                        indices[ch].pop_front();
                    }

                    bool satisfies = true;
                    for (char other = 0; other < 26; ++other)
                    {
                        if (other == ch || !to_add[other])
                        {
                            continue;
                        }
                    
                        while (indices[other].front() < last_index)
                        {
                            indices[other].pop_front();
                        }

                        if (indices[other].back() < indices[ch].front())
                        {
                            satisfies = false; 
                            break;
                        }
                    }

                    if (satisfies)
                    {
                        ret.push_back(ch + 'a');
                        to_add[ch] = false;
                        last_index = indices[ch].front();
                        break;
                    }
                }
            }
        }

        return ret;
    }
};
