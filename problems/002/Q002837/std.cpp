#include <bits/stdc++.h>
using namespace std;
const int N = 10000 + 10;
const int M = 200000 + 10;
struct edge
{
    int x, y, w;
    bool operator<(const edge &t) const
    {
        return w < t.w;
    }
};
edge e[M];
int fa[N], sz[N];
void init(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
}
int find(int x)
{
    if (x == fa[x])
        return x;
    return fa[x] = find(fa[x]);
}
bool merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
vector<int> a[11];
int c[11];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    init(n);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].w);
    }
    sort(e + 1, e + m + 1);
    int t = 0;
    for (int i = 1; i <= m; ++i)
    {
        if (merge(e[i].x, e[i].y))
            e[++t] = e[i];
    }
    for (int i = 0; i < k; ++i)
    {
        int s;
        scanf("%d%d", &c[i], &s);
        while (s--)
        {
            int x;
            scanf("%d", &x);
            a[i].push_back(x);
        }
    }
    long long ans = 1LL << 60;
    for (int mask = 0; mask < (1 << k); ++mask)
    {
        init(n);
        int cnt = 0;
        long long cost = 0;
        for (int i = 0; i < k; ++i)
        {
            if (!(mask >> i & 1))
                continue;
            cost += c[i];
            for (int x : a[i])
                cnt += merge(a[i][0], x);
        }
        for (int i = 1; i <= t; ++i)
        {
            if (merge(e[i].x, e[i].y))
            {
                cnt++;
                cost += e[i].w;
            }
        }
        if (cnt == n - 1)
            ans = min(ans, cost);
    }
    cout << (ans == (1LL << 60) ? -1 : ans);
}
