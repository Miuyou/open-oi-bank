#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, b, a[N];
long long ans[N];
struct query
{
    int x, y, id;
    int t;
    bool operator<(const query &u) const
    {
        if (x / b != u.x / b)
            return x / b < u.x / b;
        return x / b % 2 ? y > u.y : y < u.y;
    }
} v[N];
int c[N], f[N];
void add(int i, int d)
{
    int x = a[i];
    if (c[x])
        --f[c[x]];
    c[x] += d;
    if (c[x])
        ++f[c[x]];
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    b = sqrt(n);
    for (int i = 1; i <= q; ++i)
    {
        cin >> v[i].x >> v[i].y >> v[i].t;
        v[i].id = i;
    }
    sort(v + 1, v + q + 1);
    int l = 1, r = 0;
    for (int i = 1; i <= q; ++i)
    {
        int x = v[i].x, y = v[i].y;
        while (l > x)
            add(--l, 1);
        while (r < y)
            add(++r, 1);
        while (l < x)
            add(l++, -1);
        while (r > y)
            add(r--, -1);
        int j = v[i].t;
        while (f[j])
            ++j;
        ans[v[i].id] = j;
    }
    for (int i = 1; i <= q; ++i)
    {
        cout << ans[i] << '\n';
    }
}
