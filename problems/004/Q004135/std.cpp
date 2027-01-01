#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 1000000007;
const long long NEG = -(1LL << 60);
struct State
{
    long long val, ways;
};
State f[N][2];
int w[N], lockval[N], id[N], x[20], y[20];
vector<int> v[N];
State best(State a, State b)
{
    if (a.val > b.val)
        return a;
    if (b.val > a.val)
        return b;
    return {a.val, (a.ways + b.ways) % mod};
}
State add(State a, State b)
{
    if (a.val == NEG || b.val == NEG)
        return {NEG, 0};
    return {a.val + b.val, a.ways * b.ways % mod};
}
void dfs(int u, int fa)
{
    f[u][0] = {0, 1};
    f[u][1] = {w[u], 1};
    for (int z : v[u])
    {
        if (z == fa)
            continue;
        dfs(z, u);
        f[u][0] = add(f[u][0], best(f[z][0], f[z][1]));
        f[u][1] = add(f[u][1], f[z][0]);
    }
    if (lockval[u] != -1)
        f[u][lockval[u] ^ 1] = {NEG, 0};
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i < n; ++i)
    {
        int a, b;
        cin >> a >> b;
        v[a].push_back(b);
        v[b].push_back(a);
    }
    int p = 0;
    for (int i = 1; i <= k; ++i)
    {
        cin >> x[i] >> y[i];
        if (!id[x[i]])
            id[x[i]] = ++p;
    }
    State ans = {NEG, 0};
    for (int s = 0; s < (1 << p); ++s)
    {
        for (int i = 1; i <= n; ++i)
            lockval[i] = id[i] ? (s >> (id[i] - 1) & 1) : -1;
        bool ok = true;
        for (int i = 1; i <= k; ++i)
        {
            if (lockval[x[i]] != 1)
                continue;
            if (lockval[y[i]] == 1)
                ok = false;
            lockval[y[i]] = 0;
        }
        if (!ok)
            continue;
        dfs(1, 0);
        ans = best(ans, best(f[1][0], f[1][1]));
    }
    cout << ans.val << " " << ans.ways;
}
