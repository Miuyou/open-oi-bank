#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 20;
int n, k, a[N + 1], cnt;
bool has[N], vis[N], seen[N];
void dfs(int x)
{
    if (seen[x])
        return;
    seen[x] = 1;
    if (has[x] && !vis[x])
    {
        vis[x] = 1;
        ++cnt;
        dfs(((1 << k) - 1) ^ x);
    }
    for (int t = x; t; t &= t - 1)
        dfs(x ^ (t & -t));
}
int main()
{
    cin >> k >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        has[a[i]] = 1;
    }
    int ans = 0, best = 0;
    for (int i = 1; i <= n; ++i)
        if (!vis[a[i]])
        {
            ++ans;
            cnt = 1;
            vis[a[i]] = 1;
            dfs(((1 << k) - 1) ^ a[i]);
            best = max(best, cnt);
        }
    cout << ans << " " << best;
}
