#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], w[N];
long long sum[N], ans, save;
void dfs(int x, int d)
{
    if (!x)
        return;
    int u = l[x], v = r[x];
    dfs(u, d + 1);
    dfs(v, d + 1);
    sum[x] = sum[u] + sum[v] + w[x];
    ans += 1LL * w[x] * d;
    if (u)
        save = max(save, sum[l[u]] + w[u] - sum[v] - w[x]);
    if (v)
        save = max(save, sum[r[v]] + w[v] - sum[u] - w[x]);
}
int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &w[i], &l[i], &r[i]);
    dfs(s, 1);
    cout << ans - save;
}
