#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
struct edge
{
    int y, w;
};
vector<edge> v[N];

long long a[N], ans;
int cnt;
void dfs(int x, int p, long long d)
{
    d = max(d, a[x]);
    if (d >= 0)
    {
        ++cnt;
        ans += x;
    }
    for (auto e : v[x])
        if (e.y != p)
            dfs(e.y, x, d - e.w);
}

int main()
{
    int q;
    cin >> n >> q;
    fill(a + 1, a + n + 1, -1);
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    while (q--)
    {
        int x;
        long long d;
        cin >> x >> d;
        a[x] = max(a[x], d);
    }
    dfs(1, 0, -1);
    cout << cnt << ' ' << ans;
}
