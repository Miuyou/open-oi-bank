#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, b, a[N];
long long ans[N];
struct query
{
    int x, y, id;
    bool operator<(const query &u) const
    {
        if (x / b != u.x / b)
            return x / b < u.x / b;
        return x / b % 2 ? y > u.y : y < u.y;
    }
} v[N];
int c[N], cnt;
long long s[N], sum, tot;
void add(int i, int d, bool left)
{
    int x = a[i], k = 0;
    long long z = 0;
    for (int j = x; j; j -= j & -j)
    {
        k += c[j];
        z += s[j];
    }
    if (left)
        sum += d * (1LL * k * x - z);
    else
        sum += d * (tot - z - 1LL * (cnt - k) * x);
    cnt += d;
    tot += d * x;
    for (int j = x; j <= n; j += j & -j)
    {
        c[j] += d;
        s[j] += d * x;
    }
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    b = sqrt(n);
    for (int i = 1; i <= q; ++i)
    {
        cin >> v[i].x >> v[i].y;
        v[i].id = i;
    }
    sort(v + 1, v + q + 1);
    int l = 1, r = 0;
    for (int i = 1; i <= q; ++i)
    {
        int x = v[i].x, y = v[i].y;
        while (l > x)
            add(--l, 1, 1);
        while (r < y)
            add(++r, 1, 0);
        while (l < x)
            add(l++, -1, 1);
        while (r > y)
            add(r--, -1, 0);
        ans[v[i].id] = sum;
    }
    for (int i = 1; i <= q; ++i)
    {
        cout << ans[i] << '\n';
    }
}
