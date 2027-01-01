#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 998244353;
struct line
{
    long long a, b, l;
    bool operator<(const line &x) const
    {
        if (a != x.a)
            return a < x.a;
        return b > x.b;
    }
} p[N], q[N];
int build(line s[], int n)
{
    sort(s + 1, s + n + 1);
    int top = 0;
    for (int i = 1; i <= n; ++i)
    {
        line x = s[i];
        if (top && s[top].a == x.a)
            continue;
        while (top)
        {
            long long u = s[top].b - x.b, v = x.a - s[top].a;
            x.l = u > 0 ? (u - 1) / v + 1 : u / v;
            if (x.l > s[top].l)
                break;
            --top;
        }
        if (!top)
            x.l = 0;
        s[++top] = x;
    }
    return top;
}
int main()
{
    int n, m;
    long long w;
    cin >> n >> m >> w;
    for (int i = 1; i <= n; ++i)
        cin >> p[i].a >> p[i].b;
    for (int i = 1; i <= m; ++i)
    {
        cin >> q[i].a >> q[i].b;
        q[i].a = -q[i].a;
        q[i].b = -q[i].b;
    }
    n = build(p, n);
    m = build(q, m);
    int i = 1, j = 1;
    long long x = 0, cnt = 0, ans = 0;
    while (x <= w)
    {
        long long y = w;
        if (i < n)
            y = min(y, p[i + 1].l - 1);
        if (j < m)
            y = min(y, q[j + 1].l - 1);
        long long l = x, r = y, a = -p[i].a - q[j].a, b = 1 - p[i].b - q[j].b;
        if (a > 0 && b <= 0)
            l = max(l, (-b) / a + 1);
        if (a <= 0 && b <= 0)
            r = -1;
        if (a < 0 && b > 0)
            r = min(r, (b - 1) / (-a));
        if (l <= r)
        {
            cnt += r - l + 1;
            long long s = (a * (l + r) + 2 * b) % mod;
            ans = (ans + s * (r - l + 1) % mod * ((mod + 1) / 2)) % mod;
        }
        x = y + 1;
        if (i < n && p[i + 1].l == x)
            ++i;
        if (j < m && q[j + 1].l == x)
            ++j;
    }
    cout << cnt << " " << ans << "\n";
}
