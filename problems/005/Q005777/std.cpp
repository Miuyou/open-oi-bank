#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 20;
long long adj[42], c[N];
int f[N], best;
long long ans;
void dfs(int mask, int left, int num)
{
    int s = f[left] + num;
    if (s > best)
    {
        best = s;
        ans = 0;
    }
    if (s == best)
        ans += c[left];
    while (mask)
    {
        int x = __builtin_ctz(mask);
        mask ^= 1 << x;
        dfs(mask & adj[x], left & (adj[x] >> 20), num + 1);
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    int k = n / 2;
    for (int i = 1, x, y; i <= m; ++i)
    {
        cin >> x >> y;
        --x;
        --y;
        if (x >= k)
            x += 20 - k;
        if (y >= k)
            y += 20 - k;
        adj[x] |= 1LL << y;
        adj[y] |= 1LL << x;
    }
    c[0] = 1;
    for (int i = 1; i < (1 << (n - k)); ++i)
    {
        int x = __builtin_ctz(i), t = i ^ (1 << x), b = t & (adj[20 + x] >> 20);
        f[i] = max(f[t], 1 + f[b]);
        if (f[t] == f[i])
            c[i] += c[t];
        if (f[b] + 1 == f[i])
            c[i] += c[b];
    }
    dfs((1 << k) - 1, (1 << (n - k)) - 1, 0);
    cout << best << " " << ans;
}
