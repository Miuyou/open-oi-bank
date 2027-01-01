#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, id;
};
vector<edge> v[N];
int c[N], ans[N], cnt;
int dfs(int x)
{
    c[x] = 1;
    for (auto e : v[x])
    {
        if (c[e.y] == 1)
            return e.id;
        if (!c[e.y])
        {
            int bad = dfs(e.y);
            if (bad)
                return bad;
        }
    }
    c[x] = 2;
    ans[++cnt] = x;
    return 0;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back({y, i});
    }
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (c[x])
            continue;
        int bad = dfs(x);
        if (bad)
        {
            cout << -1 << " " << bad << "\n";
            return 0;
        }
    }
    for (int i = n; i >= 1; --i)
        cout << ans[i] << (i == 1 ? '\n' : ' ');
}
