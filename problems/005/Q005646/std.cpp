#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, fa[N], sz[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
bool join(int x, int y)
{
    x = get(x);
    y = get(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
void init(int len)
{
    for (int i = 1; i <= len; ++i)
        fa[i] = i, sz[i] = 1;
}

struct edge
{
    int x, y, w;
};
bool cmp(edge a, edge b)
{
    return a.w < b.w;
}
vector<edge> e;
int a[N];
int main()
{

    scanf("%d%d", &n, &m);
    int t = 1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        if (a[i] < a[t])
            t = i;
    }
    for (int i = 1; i <= n; ++i)
        if (i != t)
            e.push_back({i, t, a[i] + a[t]});
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        e.push_back({x, y, w});
    }

    init(n);
    sort(e.begin(), e.end(), cmp);
    long long ans = 0;
    for (auto cur : e)
        if (join(cur.x, cur.y))
            ans += cur.w;
    cout << ans;
}
