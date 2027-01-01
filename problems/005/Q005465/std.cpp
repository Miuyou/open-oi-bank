#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
struct edge
{
    int y, w, id;
};
vector<edge> v[N];
struct node
{
    long long h, d;
};
node f[N], a[N], b[N];
node join(node x, node y)
{
    return {max(x.h, y.h), max({x.d, y.d, x.h + y.h})};
}
node extend(node x, int w)
{
    return {x.h + w, max(x.d, x.h + w)};
}
void dfs(int x, int p)
{
    for (auto e : v[x])
        if (e.y != p)
        {
            dfs(e.y, x);
            f[x] = join(f[x], extend(f[e.y], e.w));
        }
}
void work(int x, int p, node u)
{
    int k = v[x].size();
    vector<node> s(k + 1);
    s[0] = u;
    for (int i = 0; i < k; ++i)
    {
        auto e = v[x][i];
        s[i + 1] = s[i];
        if (e.y != p)
            s[i + 1] = join(s[i], extend(f[e.y], e.w));
    }
    node t = {};
    for (int i = k - 1; i >= 0; --i)
    {
        auto e = v[x][i];
        if (e.y == p)
            continue;
        node z = join(s[i], t);
        a[e.id] = z;
        b[e.id] = f[e.y];
        work(e.y, x, extend(z, e.w));
        t = join(t, extend(f[e.y], e.w));
    }
}
int len[N];
void init()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        len[i] = w;
        v[x].push_back({y, w, i});
        v[y].push_back({x, w, i});
    }
    dfs(1, 0);
    work(1, 0, {0, 0});
}

int main()
{
    cin >> n;
    init();
    int k = 0;
    long long sum = 0;
    for (int i = 1; i < n; ++i)
        if (max(a[i].d, b[i].d) < f[1].d)
        {
            ++k;
            sum += len[i];
        }
    cout << k << ' ' << sum;
}
