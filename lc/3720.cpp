class Solution {
public:
    string lexGreaterPermutation(string s, string target) {
        array<int,26> cnt {};
        for (char ch : s)
        {
            ++cnt[ch - 'a'];
        }

        const int sz = s.size();
        string ret; 
        ret.reserve(sz);

        for (int i = 0; i < sz; ++i)
        {
            if (i < sz - 1 && cnt[target[i] - 'a'] > 0)
            {
                ret.push_back(target[i]);
                --cnt[target[i] - 'a'];
            }
            else
            {
                // We can't add target[i], so try add next greatest char.
                for (char succ = target[i] + 1; succ <= 'z'; ++succ)
                {
                    if (cnt[succ - 'a'] > 0)
                    {
                        ret.push_back(succ);
                        --cnt[succ - 'a'];
                        add_smallest_perm(ret, cnt);
                        return ret;
                    }
                } 
                
                // Otherwise, backtrack and try increase the right-most char in ret.
                for (int idx = i - 1; idx >= 0; --idx)
                {
                    for (char succ = target[idx] + 1; succ <= 'z'; ++succ)
                    {
                        if (cnt[succ - 'a'] > 0)
                        {
                            ++cnt[ret[idx] - 'a'];
                            ret[idx] = succ;
                            --cnt[succ - 'a'];
                            add_smallest_perm(ret, cnt);
                            return ret;
                        }
                    }
                    ++cnt[ret.back() - 'a'];
                    ret.pop_back();
                }

                return "";
            }
        }

        return ret;
    }

    void add_smallest_perm(string& s, array<int,26> cnt)
    {
        for (int i = 0; i < 26; ++i)
        {
            while (cnt[i])
            {
                s.push_back(i + 'a');
                --cnt[i];
            }
        }
    }
};
