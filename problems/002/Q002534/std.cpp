#include <bits/stdc++.h>
using namespace std;
int w[30], ban[30], n;
long long ans;
void dfs(int s, long long sum)
{
    ans = max(ans, sum);
    long long bound = sum;
    int p = -1;
    for (int i = 0; i < n; ++i)
        if (s >> i & 1)
        {
            bound += w[i];
            if (p == -1 || w[i] > w[p])
                p = i;
        }
    if (bound <= ans)
        return;
    s ^= 1 << p;
    dfs(s & ~ban[p], sum + w[p]);
    dfs(s, sum);
}
int main()
{
    int m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> w[i];
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        u--, v--;
        ban[u] |= 1 << v;
        ban[v] |= 1 << u;
    }
    dfs((1 << n) - 1, 0);
    cout << ans;
}
