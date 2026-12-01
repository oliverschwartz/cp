class Solution {
public:
    enum class State : std::uint8_t
    {
        NONE = 0, 
        ONLY_LOWER = 1,
        SPECIAL = 2,
        VIOLATED = 3,
    };

    int numberOfSpecialChars(string word) {
        std::array<State, 26> states {}; 
        
        for (const char c : word)
        {
            const bool upper = std::isupper(c);
            const char lowerc = std::tolower(c);
            switch (states[lowerc-'a'])
            {
                case State::NONE:
                    states[lowerc-'a'] = upper ? State::VIOLATED : State::ONLY_LOWER;
                    break;
                case State::ONLY_LOWER:
                    if (upper)
                    {
                        states[lowerc-'a'] = State::SPECIAL;
                    }
                    break;
                case State::SPECIAL:
                    if (!upper)
                    {
                        states[lowerc-'a'] = State::VIOLATED;
                    }
                    break;
                case State::VIOLATED:
                    break;
            }
        }

        int cnt = 0;
        for (char i = 0; i < 26; ++i)
        {
            cnt += states[i] == State::SPECIAL;
        }
        return cnt;
    }
};
