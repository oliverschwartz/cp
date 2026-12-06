#include <bits/stdc++.h>

// Hackernews count inversions in O(nlogn) time. 
using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);
 
/*
 * Complete the 'countInversions' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts INTEGER_ARRAY arr as parameter.
 */

void msort(vector<int>& arr, int lo, int hi, long long& inv_cnt)
{
    static std::array<int, 100000> tmp{};
    
    if (lo >= hi)
    {
        return; 
    }
    
    int mid = lo + (hi - lo) / 2;
    msort(arr, lo, mid, inv_cnt); 
    msort(arr, mid + 1, hi, inv_cnt);
    
    int l_idx = lo; 
    int r_idx = mid + 1; 
    int w_idx = 0;
    while (true) 
    {
        const bool left_has = l_idx <= mid;
        const bool right_has = r_idx <= hi;
        if (!(left_has || right_has)) { break; }
        
        if (!right_has || (left_has && arr[l_idx] <= arr[r_idx]))
        {
            tmp[w_idx] = arr[l_idx];
            ++l_idx;
        }
        else
        {
            tmp[w_idx] = arr[r_idx];
            ++r_idx;
            inv_cnt += (mid - l_idx + 1);
        }
        ++w_idx;
    }
    
    for (int i = lo; i <= hi; ++i)
    {
        arr[i] = tmp[i - lo];
    }
}

long long countInversions(vector<int> arr) 
{
    long long inv_cnt = 0;
    msort(arr, 0, arr.size() - 1, inv_cnt);
    return inv_cnt;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        string arr_temp_temp;
        getline(cin, arr_temp_temp);

        vector<string> arr_temp = split(rtrim(arr_temp_temp));

        vector<int> arr(n);

        for (int i = 0; i < n; i++) {
            int arr_item = stoi(arr_temp[i]);

            arr[i] = arr_item;
        }

        long result = countInversions(arr);

        fout << result << "\n";
    }

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
