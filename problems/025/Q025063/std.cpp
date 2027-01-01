#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, k, sz[N], w[N], lg[N], f[N];
vector<int> v[N];

void dfs(int x, int fa)
{
    sz[x] = 1;
    for (int y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        sz[x] += sz[y];
        f[1] += w[sz[y]];
    }
}

void work(int x, int fa)
{
    for (int y : v[x])
    {
        if (y == fa)
            continue;
        f[y] = f[x] - w[sz[y]] + w[n - sz[y]];
        work(y, x);
    }
}

int main()
{
    cin >> n >> k;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 2; i <= n; ++i)
        lg[i] = lg[(i + 1) / 2] + 1;
    for (int s = 1; s < n; ++s)
    {
        int l = max(1, k - (n - s)), r = min(s, k);
        w[s] = lg[r - l + 2];
    }
    dfs(1, 0);
    work(1, 0);
    int ans = *min_element(f + 1, f + n + 1);
    cout << ans << " " << count(f + 1, f + n + 1, ans);
}
