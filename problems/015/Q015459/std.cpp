#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int c[N], b[N], last[N], pre[N], ans[N];
vector<int> son[N];
void dfs(int x, int d, int l)
{
    int v = c[x], t = last[v];
    if (t && d - t - 1 < b[v])
        l = max(l, t + 1);
    last[v] = d;
    ans[x] = pre[d - 1];
    if (l > 1)
        ans[x] = (ans[x] - pre[l - 2] + mod) % mod;
    pre[d] = (pre[d - 1] + ans[x]) % mod;
    for (int y : son[x])
        dfs(y, d + 1, l);
    last[v] = t;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            son[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    pre[0] = 1;
    dfs(1, 1, 1);
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << ans[i];
    }
}
