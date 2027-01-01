#include <bits/stdc++.h>
using namespace std;
vector<int> p[26];
int c[26], h[26];
int main()
{
    string s, t, ans;
    cin >> s >> t;
    int n = s.size(), m = t.size();
    for (int i = 0; i < n; ++i)
        p[s[i] - 'a'].push_back(i);
    for (char x : t)
        ++c[x - 'a'];
    for (int i = 0; i < 26; ++i)
    {
        if (c[i] > (int)p[i].size())
        {
            cout << -1;
            return 0;
        }
    }
    int l = 0;
    for (int j = 0; j < m; ++j)
    {
        int r = n;
        for (int i = 0; i < 26; ++i)
        {
            if (c[i])
                r = min(r, p[i][p[i].size() - c[i]]);
        }
        for (int i = 0; i < 26; ++i)
        {
            if (!c[i])
                continue;
            while (p[i][h[i]] < l)
                ++h[i];
            if (p[i][h[i]] <= r)
            {
                ans += 'a' + i;
                l = p[i][h[i]] + 1;
                --c[i];
                break;
            }
        }
    }
    cout << ans;
}
