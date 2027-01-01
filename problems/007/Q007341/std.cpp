#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
int n, m, last, grid[30][8], cost[30][8], a[9], b[9];
char row[10];
unordered_map<ull, long long> f, g;
ull encode()
{
    int mp[10] = {}, tot = 0;
    ull key = 0;
    for (int i = 0; i <= m; ++i)
    {
        if (b[i] && !mp[b[i]])
            mp[b[i]] = ++tot;
        key |= (ull)mp[b[i]] << (4 * i);
    }
    return key;
}
void put(long long x)
{
    ull key = encode();
    auto it = g.find(key);
    if (it == g.end() || x < it->second)
        g[key] = x;
}
int main()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
    {
        cin >> row;
        for (int j = 0; j < m; ++j)
        {
            grid[i][j] = row[j] == '.';
            if (grid[i][j])
                last = i * m + j;
        }
    }
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            cin >> cost[i][j];
    f[0] = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
        {
            g.clear();
            for (auto [key, value] : f)
            {
                for (int k = 0; k <= m; ++k)
                    a[k] = key >> (4 * k) & 15;
                memcpy(b, a, sizeof b);
                int x = a[0], y = a[j + 1];
                b[0] = b[j + 1] = 0;
                if (!grid[i][j])
                {
                    if (!x && !y)
                        put(value);
                    continue;
                }
                bool right = j + 1 < m && grid[i][j + 1], down = i + 1 < n && grid[i + 1][j];
                if (!x && !y)
                {
                    if (right && down)
                    {
                        b[0] = b[j + 1] = 9;
                        put(value + cost[i][j]);
                    }
                }
                else if (!x || !y)
                {
                    int z = x ? x : y;
                    if (right)
                    {
                        b[0] = z;
                        b[j + 1] = 0;
                        put(value + (y ? cost[i][j] : 0));
                    }
                    if (down)
                    {
                        b[0] = 0;
                        b[j + 1] = z;
                        put(value + (x ? cost[i][j] : 0));
                    }
                }
                else
                {
                    if (x == y)
                    {
                        if (i * m + j != last)
                            continue;
                    }
                    else
                    {
                        for (int k = 0; k <= m; ++k)
                            if (b[k] == y)
                                b[k] = x;
                    }
                    put(value + cost[i][j]);
                }
            }
            f.swap(g);
        }
    cout << (f.count(0) ? f[0] : -1) << '\n';
}
