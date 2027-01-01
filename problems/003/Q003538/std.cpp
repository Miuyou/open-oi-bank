#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct Edge
{
    int u, v, a, b;
    long long w;
    bool operator<(const Edge &t) const
    {
        return w < t.w;
    }
} e[N];
int n, m, f[N];
int find(int x)
{
    if (x == f[x])
        return x;
    return f[x] = find(f[x]);
}
bool check(int x)
{
    for (int i = 1; i <= m; ++i)
        e[i].w = e[i].a - 1LL * x * e[i].b;
    sort(e + 1, e + m + 1);
    iota(f + 1, f + n + 1, 1);
    int cnt = 0;
    long long s = 0;
    for (int i = 1; i <= m; ++i)
    {
        int u = find(e[i].u), v = find(e[i].v);
        if (u == v)
            continue;
        f[u] = v;
        s += e[i].w;
        cnt++;
    }
    return cnt == n - 1 && s <= 0;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        scanf("%d%d%d%d", &e[i].u, &e[i].v, &e[i].a, &e[i].b);
    int l = 0, r = 1000000;
    if (!check(r))
    {
        cout << -1;
        return 0;
    }
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
