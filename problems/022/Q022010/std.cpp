#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 12;
int a[N], cnt[N + 1], lg[N + 1], f[N * 2][65], k;
void dfs(int u, int l, int len)
{
    for (int i = l; i < l + len; ++i)
        ++cnt[a[i]];
    int cost = 0;
    for (int i = l; i < l + len; ++i)
    {
        int x = a[i];
        if (cnt[x])
        {
            cost += cnt[x] * (lg[len] - lg[cnt[x]]);
            cnt[x] = 0;
        }
    }
    fill(f[u], f[u] + k + 1, cost);
    if (len == 1)
        return;
    dfs(u * 2, l, len / 2);
    dfs(u * 2 + 1, l + len / 2, len / 2);
    for (int t = 1; t <= k; ++t)
    {
        for (int i = 0; i < t; ++i)
        {
            f[u][t] = min(f[u][t], f[u * 2][i] + f[u * 2 + 1][t - 1 - i]);
        }
    }
}
int main()
{
    int d;
    cin >> d >> k;
    int n = 1 << d;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; i *= 2)
        lg[i] = lg[i / 2] + 1;
    dfs(1, 0, n);
    cout << f[1][k];
}
