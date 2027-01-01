#include <bits/stdc++.h>
using namespace std;
const int N = 50010, inf = 1000000000;
int c[N], cnt[1024], f[512], g[512];
char s[N];
int main()
{
    int n, k;
    cin >> n >> k >> (s + 1);
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    int m = 1 << (k - 1);
    for (int i = 0; i < 2 * m; ++i)
        for (int j = 1; j < k; ++j)
            cnt[i] += ((i >> j) ^ (i >> (j - 1))) & 1;
    fill(f + 1, f + m, inf);
    for (int i = 1; i <= n; ++i)
    {
        int l = 0, r = k - 1;
        if (i >= k)
            cin >> l >> r;
        fill(g, g + m, inf);
        for (int u = 0; u < m; ++u)
        {
            if (f[u] == inf)
                continue;
            for (int b = 0; b < 2; ++b)
            {
                int v = 2 * u + b;
                if (i >= k && (cnt[v] < l || cnt[v] > r))
                    continue;
                int x = v % m;
                g[x] = min(g[x], f[u] + (s[i] - '0' == b ? 0 : c[i]));
            }
        }
        copy(g, g + m, f);
    }
    int ans = *min_element(f, f + m);
    cout << (ans == inf ? -1 : ans);
}
