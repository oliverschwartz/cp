class Solution {
public:
    struct PairHash 
    {
        size_t operator()(const std::pair<int, int>& p) const 
        {
            return std::hash<long long>()(((long long)p.first << 32) ^ (unsigned int)p.second);
        }
    };
    struct PairPairHash {
        size_t operator()(const std::pair<std::pair<int, int>, int>& p) const 
        {
            size_t h1 = PairHash()(p.first);
            size_t h2 = std::hash<int>()(p.second);
            // boost::hash_combine-style mixing
            return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
        }
    };

    int minMoves(vector<string>& classroom, int max_e) 
    {
        const int m = classroom.size();
        const int n = classroom[0].size();
        
        int next_id = 0; 
        unordered_map<pair<int,int>, int, PairHash> litter_ids; 
        unordered_map<pair<pair<int,int>,int>, int, PairPairHash> cell_to_eng; 

        struct elem { pair<int,int> pos; int energy; int litmask; };
        deque<elem> q; 

        for (int i = 0; i < m; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                if (classroom[i][j] == 'S')
                {
                    q.push_back(elem{.pos={i, j}, .energy=max_e, .litmask=0});
                    cell_to_eng[{{i, j}, 0}] = max_e;
                }
                else if (classroom[i][j] == 'L')
                {
                    litter_ids[{i, j}] = next_id++;
                }
            }
        }

        if (next_id == 0)
        {
            return 0;
        }
        
        const int complete_mask = (1 << next_id) - 1;

        int moves = 0; 

        while (q.size())
        {
            const int sz = q.size(); 
            for (int cnt = 0; cnt < sz; ++cnt)
            {
                elem front = q.front();
                const int x = front.pos.first;
                const int y = front.pos.second;
                int mask = front.litmask;
                if (mask == complete_mask)
                {
                    return moves;
                }
                q.pop_front();
                        
                auto eit = cell_to_eng.find({{x, y}, mask});
                if ((eit != cell_to_eng.end() && eit->second > front.energy) || front.energy == 0)
                {
                    continue;
                }

                constexpr int deltas[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
                for (auto& nbor : deltas)
                {
                    const int newx = x + nbor[0];
                    const int newy = y + nbor[1];
                    if (0 <= newx && newx < m && 0 <= newy && newy < n && classroom[newx][newy] != 'X')
                    {
                        int new_mask = front.litmask;
                        auto lit_it = litter_ids.find({newx, newy}); 
                        if (lit_it != litter_ids.end())
                        {
                            new_mask = new_mask | (1 << lit_it->second);
                        }

                        auto it = cell_to_eng.find({{newx, newy}, new_mask});
                        const int new_eng = classroom[newx][newy] == 'R' ? max_e : front.energy - 1;

                        // only visit a cell if (we have not been there before )
                        if (it == cell_to_eng.end() || (new_eng > it->second)) 
                        {
                            q.push_back(elem{{newx, newy}, new_eng, new_mask});
                            cell_to_eng[{{newx,newy},new_mask}] = new_eng;
                        }
                    }
                }
            }

            ++moves;
        }

        return -1;
    }
};
