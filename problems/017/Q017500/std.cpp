#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
const long long inf = 1LL << 60;
struct edge
{
    int v, c, w;
};
struct state
{
    long long val = -inf;
    int cnt = 0;
} f[N][2];
vector<edge> e[N];
void update(state &a, state b)
{
    if (a.val < b.val)
        a = b;
    else if (a.val == b.val)
        a.cnt = (a.cnt + b.cnt) % mod;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, c, w;
        cin >> u >> v >> c >> w;
        e[u].push_back({v, c, w});
    }
    f[1][0] = f[1][1] = {0, 1};
    for (int i = 1; i <= n; ++i)
    {
        for (auto t : e[i])
        {
            state a = f[i][1 - t.c];
            if (a.val == -inf)
                continue;
            a.val += t.w;
            update(f[t.v][t.c], a);
        }
    }
    state ans = f[n][0];
    update(ans, f[n][1]);
    if (ans.val == -inf)
        cout << "Impossible 0";
    else
        cout << ans.val << " " << ans.cnt;
}
