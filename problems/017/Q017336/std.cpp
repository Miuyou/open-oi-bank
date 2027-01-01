#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int m, k[75];
int trans(int s, int mask)
{
    int v[6] = {}, have = 0, touch = 0;
    for (int j = 0; j < m; ++j)
    {
        int x = s >> (3 * j) & 7;
        if (x)
            have |= 1 << x;
        if (mask >> j & 1)
        {
            if (x)
                touch |= 1 << x;
            v[j] = x ? x : 7 + j;
        }
    }
    if (have != touch)
        return -1;
    for (int j = 1; j < m; ++j)
        if (v[j] && v[j - 1])
        {
            int a = v[j - 1], b = v[j];
            if (a != b)
            {
                for (int i = 0; i < m; ++i)
                    if (v[i] == b)
                        v[i] = a;
            }
        }
    int id[14] = {}, cnt = 0, t = 0;
    for (int j = 0; j < m; ++j)
        if (v[j])
        {
            if (!id[v[j]])
                id[v[j]] = ++cnt;
            t |= id[v[j]] << (3 * j);
        }
    return t;
}
int main()
{
    int n;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> k[i];
    map<int, int> f;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        string a;
        cin >> a;
        int ban = 0;
        for (int j = 0; j < m; ++j)
            if (a[j] == '#')
                ban |= 1 << j;
        map<int, int> g;
        for (int mask = 1; mask < (1 << m); ++mask)
        {
            if ((mask & ban) || __builtin_popcount(mask) != k[i])
                continue;
            for (auto [s, c] : f)
            {
                int t = trans(s, mask);
                if (t >= 0)
                    g[t] = (g[t] + c) % mod;
            }
        }
        f.swap(g);
    }
    int ans = 0;
    for (auto [s, c] : f)
    {
        bool ok = true;
        for (int j = 0; j < m; ++j)
            if ((s >> (3 * j) & 7) > 1)
                ok = false;
        if (ok)
            ans = (ans + c) % mod;
    }
    cout << ans;
}
