#include <bits/stdc++.h>
using namespace std;
int a[260][510], col[510], s[510], cnt[1000010];
int main()
{
    int n, m, k, t;
    cin >> n >> m >> k >> t;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int x;
            scanf("%d", &x);
            a[i][j] = (x % k + k) % k;
        }
    }
    long long ans = 0;
    for (int u = 1; u <= n; ++u)
    {
        fill(col + 1, col + m + 1, 0);
        for (int v = u; v <= n; ++v)
        {
            cnt[0] = 1;
            for (int j = 1; j <= m; ++j)
            {
                col[j] = (col[j] + a[v][j]) % k;
                s[j] = (s[j - 1] + col[j]) % k;
                ans += cnt[(s[j] - t + k) % k];
                ++cnt[s[j]];
            }
            for (int j = 0; j <= m; ++j)
                cnt[s[j]] = 0;
        }
    }
    cout << ans;
}
