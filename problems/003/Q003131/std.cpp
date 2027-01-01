#include <bits/stdc++.h>
using namespace std;
map<string, int> mp;
int main()
{
    int n, h;
    cin >> n >> h;
    for (int id = 1; id <= n; ++id)
    {
        vector<string> a(h);
        for (auto &s : a)
            cin >> s;
        string best;
        for (int k = 0; k < 4; ++k)
        {
            for (int side = 0; side < 2; ++side)
            {
                char c[26] = {}, last = 'a';
                string s;
                for (auto &row : a)
                {
                    for (char x : row)
                    {
                        if (!c[x - 'a'])
                            c[x - 'a'] = last++;
                        s += c[x - 'a'];
                    }
                    reverse(row.begin(), row.end());
                }
                if (best.empty() || s < best)
                    best = s;
            }
            vector<string> b = a;
            for (int i = 0; i < h; ++i)
                for (int j = 0; j < h; ++j)
                    b[j][h - 1 - i] = a[i][j];
            a.swap(b);
        }
        cout << mp.emplace(best, id).first->second << "\n";
    }
}
