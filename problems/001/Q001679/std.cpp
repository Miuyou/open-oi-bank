#include <bits/stdc++.h>
using namespace std;
int n, k, ban[15], group[15], ans;
void dfs(int i, int cnt)
{
    if (cnt + n - i < k)
        return;
    if (i == n)
    {
        ans++;
        return;
    }
    for (int j = 0; j < cnt; ++j)
    {
        if (group[j] & ban[i])
            continue;
        group[j] |= 1 << i;
        dfs(i + 1, cnt);
        group[j] ^= 1 << i;
    }
    if (cnt < k)
    {
        group[cnt] = 1 << i;
        dfs(i + 1, cnt + 1);
        group[cnt] = 0;
    }
}
int main()
{
    int m;
    cin >> n >> k >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        ban[v - 1] |= 1 << (u - 1);
    }
    dfs(0, 0);
    cout << ans;
}
