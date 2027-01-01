#include <bits/stdc++.h>
using namespace std;
const int N = 120, mod = 1000000007;
int p[N][5], mask[N], f[N], g[N], a[5];
vector<int> pre[N];
int main()
{
    int n, m;
    cin >> n >> m;
    int v[5] = {0, 1, 2, 3, 4}, k = 0;
    do
    {
        copy(v, v + m, p[k]);
        for (int i = 1; i < m; ++i)
        {
            int x = min(v[i - 1], v[i]), y = max(v[i - 1], v[i]);
            mask[k] |= 1 << (x * m + y);
        }
        ++k;
    } while (next_permutation(v, v + m));
    for (int i = 0; i < k; ++i)
    {
        for (int j = 0; j < k; ++j)
            if (!(mask[i] & mask[j]))
                pre[i].push_back(j);
    }
    for (int t = 1; t <= n; ++t)
    {
        for (int j = 0; j < m; ++j)
            cin >> a[j];
        fill(g, g + k, 0);
        for (int i = 0; i < k; ++i)
        {
            bool ok = true;
            for (int j = 0; j < m; ++j)
                if (a[j] && a[j] != p[i][j] + 1)
                    ok = false;
            if (!ok)
                continue;
            if (t == 1)
                g[i] = 1;
            else
                for (int j : pre[i])
                    g[i] = (g[i] + f[j]) % mod;
        }
        copy(g, g + k, f);
    }
    int ans = 0;
    for (int i = 0; i < k; ++i)
        ans = (ans + f[i]) % mod;
    cout << ans;
}
