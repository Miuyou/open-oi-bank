#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 1000000007;
vector<int> v[N];
int color[N], c[2], f[N], g[N];
bool dfs(int x, int t)
{
    color[x] = t;
    ++c[t];
    for (int y : v[x])
    {
        if (color[y] == t)
            return 0;
        if (color[y] == -1 && !dfs(y, t ^ 1))
            return 0;
    }
    return 1;
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    fill(color + 1, color + n + 1, -1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
        if (color[i] == -1)
        {
            c[0] = c[1] = 0;
            if (!dfs(i, 0))
            {
                cout << 0;
                return 0;
            }
            fill(g, g + k + 1, 0);
            for (int j = 0; j <= k; ++j)
            {
                for (int t = 0; t < 2; ++t)
                    if (j + c[t] <= k)
                    {
                        g[j + c[t]] = (g[j + c[t]] + f[j]) % mod;
                    }
            }
            copy(g, g + k + 1, f);
        }
    cout << f[k];
}
