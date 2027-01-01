#include <bits/stdc++.h>
using namespace std;
bool match(const string &s, const string &p, int i)
{
    char f[26] = {}, g[26] = {};
    for (int j = 0; j < (int)p.size(); ++j)
    {
        char x = p[j], y = s[i + j];
        if (f[x - 'a'] && f[x - 'a'] != y)
            return false;
        if (g[y - 'a'] && g[y - 'a'] != x)
            return false;
        f[x - 'a'] = y;
        g[y - 'a'] = x;
    }
    return true;
}
int main()
{
    string s, p;
    cin >> s >> p;
    int n = s.size(), m = p.size(), cnt = 0, pos = 0;
    for (int i = 0; i + m <= n; ++i)
        if (match(s, p, i))
        {
            ++cnt;
            if (!pos)
                pos = i + 1;
        }
    cout << cnt << " " << pos;
}
