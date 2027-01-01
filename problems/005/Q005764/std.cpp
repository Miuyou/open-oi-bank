#include <bits/stdc++.h>
using namespace std;
struct edge
{
    int x, y, w, id;
};
vector<int> solve(int n, int r, const vector<edge> &e)
{
    vector<int> in(n, -1), col(n, -1), vis(n, -1);
    for (int i = 0; i < (int)e.size(); ++i)
    {
        int y = e[i].y;
        if (y == r)
            continue;
        if (in[y] == -1 || e[i].w < e[in[y]].w)
            in[y] = i;
    }
    int cnt = 0;
    for (int i = 0; i < n; ++i)
    {
        int x = i;
        while (x != r && col[x] == -1 && vis[x] == -1)
        {
            vis[x] = i;
            x = e[in[x]].x;
        }
        if (x == r || col[x] != -1 || vis[x] != i)
            continue;
        do
        {
            col[x] = cnt;
            x = e[in[x]].x;
        } while (col[x] == -1);
        ++cnt;
    }
    if (!cnt)
        return in;
    for (int i = 0; i < n; ++i)
        if (col[i] == -1)
            col[i] = cnt++;
    vector<edge> v;
    for (int i = 0; i < (int)e.size(); ++i)
    {
        int x = e[i].x, y = e[i].y;
        if (col[x] == col[y] || y == r)
            continue;
        v.push_back({col[x], col[y], e[i].w - e[in[y]].w, i});
    }
    vector<int> res = solve(cnt, col[r], v);
    for (int j : res)
        if (j != -1)
        {
            int i = v[j].id;
            in[e[i].y] = i;
        }
    return in;
}
int main()
{
    int n, m;
    cin >> n >> m;
    vector<edge> e;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        e.push_back({0, i, w, 0});
    }
    while (m--)
    {
        int x, y, w;
        cin >> x >> y >> w;
        e.push_back({x, y, w, 0});
    }
    vector<int> a = solve(n + 1, 0, e);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += e[a[i]].w;
    cout << ans << '\n';
    for (int i = 1; i <= n; ++i)
        cout << e[a[i]].x << (i == n ? '\n' : ' ');
}
