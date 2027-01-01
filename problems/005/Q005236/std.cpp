#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], w[N], last[N], pre[N], num[N], c[N * 4];
long long s[N], mx[N * 4], tag[N * 4];
void up(int p)
{
    int x = p * 2, y = x + 1;
    mx[p] = max(mx[x], mx[y]) + tag[p];
    c[p] = (mx[x] >= mx[y] ? c[x] : 0) + (mx[y] >= mx[x] ? c[y] : 0);
}
void add(int p, int l, int r, int x, int y, long long d)
{
    if (x <= l && r <= y)
    {
        if (!c[p])
        {
            mx[p] = d;
            c[p] = 1;
        }
        else
        {
            mx[p] += d;
            tag[p] += d;
        }
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        add(p * 2, l, m, x, y, d);
    if (y > m)
        add(p * 2 + 1, m + 1, r, x, y, d);
    up(p);
}

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = n; i; --i)
    {
        int x = a[i];
        s[i] = s[i + 1];
        if (!num[x])
            s[i] += w[x];
        if (num[x] == 1)
            s[i] -= w[x];
        ++num[x];
    }
    fill(mx, mx + 4 * N, -(1LL << 60));
    long long f = 0, ans = -(1LL << 60), cnt = 0;
    for (int i = 1; i < n; ++i)
    {
        int x = a[i], p = last[x], t = pre[x];
        if (i > 1)
        {
            add(1, 1, n, max(1, p), i - 1, w[x]);
            if (p > 1)
                add(1, 1, n, max(1, t), p - 1, -w[x]);
            long long z = mx[1] + s[i + 1];
            if (z > ans)
            {
                ans = z;
                cnt = 0;
            }
            if (z == ans)
                cnt += c[1];
        }
        if (!p)
            f += w[x];
        else if (!t)
            f -= w[x];
        pre[x] = p;
        last[x] = i;
        add(1, 1, n, i, i, f);
    }
    cout << ans << ' ' << cnt;
}
