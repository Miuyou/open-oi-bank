#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int f[30][N];
long long sum[30][N], mn[30][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &f[0][i]);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &sum[0][i]);
        mn[0][i] = sum[0][i];
    }
    for (int j = 1; j < 30; ++j)
    {
        for (int i = 1; i <= n; ++i)
        {
            int x = f[j - 1][i];
            f[j][i] = f[j - 1][x];
            sum[j][i] = sum[j - 1][i] + sum[j - 1][x];
            mn[j][i] = min(mn[j - 1][i], sum[j - 1][i] + mn[j - 1][x]);
        }
    }
    while (q--)
    {
        int x, k, ans = 0;
        long long b;
        scanf("%d%lld%d", &x, &b, &k);
        for (int j = 29; j >= 0; --j)
        {
            if (ans + (1 << j) > k || b + mn[j][x] < 0)
                continue;
            b += sum[j][x];
            ans += 1 << j;
            x = f[j][x];
        }
        printf("%d\n", ans);
    }
}
