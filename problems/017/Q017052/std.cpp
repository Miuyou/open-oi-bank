#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int a[510], f[3][10010], g[3][10010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1, greater<int>());
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int r = 0; r < 3; ++r)
            copy(f[r], f[r] + m + 1, g[r]);
        int c[3] = {a[i], (a[i] + 1) / 2, 0};
        for (int r = 0; r < 3; ++r)
        {
            int u = (r + 1) % 3;
            for (int j = c[r]; j <= m; ++j)
                g[u][j] = (g[u][j] + f[r][j - c[r]]) % mod;
        }
        memcpy(f, g, sizeof(f));
    }
    int ans = mod - 1;
    for (int j = 0; j <= m; ++j)
        ans = (ans + f[0][j]) % mod;
    cout << ans;
}
