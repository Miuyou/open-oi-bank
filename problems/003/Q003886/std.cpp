#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int n, m;
char a[65][10];
map<int, int> f, g;
void add(int d[], int v)
{
    int id[9] = {}, cnt = 0, s = 0;
    for (int i = 0; i < m; ++i)
    {
        int x = d[i];
        if (x && !id[x])
            id[x] = ++cnt;
        s |= id[x] << (3 * i);
    }
    g[s] = (g[s] + v) % mod;
}
int main()
{
    cin >> n >> m;
    int last = 0;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
            if (a[i][j] == '.')
                last = i * m + j;
    }
    f[0] = 1;
    for (int p = 0; p <= last; ++p)
    {
        int i = p / m, j = p % m;
        g.clear();
        for (auto [s, v] : f)
        {
            int x = s >> (3 * j) & 7, y = j ? (s >> (3 * j - 3) & 7) : 0;
            for (int mask = 0; mask < 4; ++mask)
            {
                if (a[i][j] == '#' && mask)
                    continue;
                if ((mask & 1) && !x)
                    continue;
                if ((mask & 2) && !y)
                    continue;
                if (mask == 3 && x == y)
                    continue;
                int d[7] = {};
                for (int z = 0; z < m; ++z)
                    d[z] = s >> (3 * z) & 7;
                d[j] = 0;
                if (x && !(mask & 1) && find(d, d + m, x) == d + m)
                    continue;
                if (a[i][j] == '.')
                {
                    d[j] = (mask & 1) ? x : ((mask & 2) ? y : m + 1);
                    if (mask == 3)
                    {
                        for (int z = 0; z < m; ++z)
                            if (d[z] == y)
                                d[z] = x;
                    }
                }
                add(d, v);
            }
        }
        f.swap(g);
    }
    int ans = 0;
    for (auto [s, v] : f)
    {
        int ok = 1;
        for (int j = 0; j < m; ++j)
            if ((s >> (3 * j) & 7) > 1)
                ok = 0;
        if (ok)
            ans = (ans + v) % mod;
    }
    cout << ans;
}
