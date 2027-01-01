#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, a[N], cnt[N], pos[N], v[N], ans[N], b, sum, l = 1, r;
struct query
{
    int x, y, t, id;
    bool operator<(const query &u) const
    {
        if (x / b != u.x / b)
            return x / b < u.x / b;
        if (y / b != u.y / b)
            return y / b < u.y / b;
        return t < u.t;
    }
} p[N];
void add(int x, int d)
{
    if (cnt[x] == x)
        sum -= x;
    cnt[x] += d;
    if (cnt[x] == x)
        sum += x;
}
void change(int t)
{
    int i = pos[t];
    if (l <= i && i <= r)
    {
        add(a[i], -1);
        add(v[t], 1);
    }
    swap(a[i], v[t]);
}
int main()
{
    cin >> n >> q;
    b = pow(n + q, 2.0 / 3);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int m = 0, t = 0;
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1)
        {
            pos[++t] = x;
            v[t] = y;
        }
        else
        {
            ++m;
            p[m] = {x, y, t, m};
        }
    }
    sort(p + 1, p + m + 1);
    t = 0;
    for (int i = 1; i <= m; ++i)
    {
        while (t < p[i].t)
            change(++t);
        while (t > p[i].t)
            change(t--);
        while (l > p[i].x)
            add(a[--l], 1);
        while (r < p[i].y)
            add(a[++r], 1);
        while (l < p[i].x)
            add(a[l++], -1);
        while (r > p[i].y)
            add(a[r--], -1);
        ans[p[i].id] = sum;
    }
    for (int i = 1; i <= m; ++i)
        cout << ans[i] << '\n';
}
