#include <bits/stdc++.h>
using namespace std;
const int C = 100010, M = 400010;
long long a[C], b[C], t[M], u[M], v[M];
pair<long long, int> e[M];
int tot;
void add(long long l, long long r, int d)
{
    e[++tot] = {l, d};
    e[++tot] = {r + 1, -d};
}
long long get(long long d)
{
    int i = upper_bound(t + 1, t + tot + 1, d) - t - 1;
    return (d + 1) * u[i] - v[i];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int c, x, y;
        cin >> c >> x >> y;
        a[c] += x;
        b[c] += y;
    }
    long long x = 0, y = 0;
    for (int c = 1; c <= 100000; ++c)
    {
        if (a[c] && b[c])
        {
            long long l = x + 1, r = x + a[c], p = y + 1, h = y + b[c];
            add(p - r, p - l, 1);
            add(h - r + 1, h - l + 1, -1);
        }
        x += a[c];
        y += b[c];
    }
    sort(e + 1, e + tot + 1);
    for (int i = 1; i <= tot; ++i)
    {
        t[i] = e[i].first;
        u[i] = u[i - 1] + e[i].second;
        v[i] = v[i - 1] + t[i] * e[i].second;
    }
    while (q--)
    {
        long long s;
        cin >> s;
        cout << get(s) + get(s - x) << "\n";
    }
}
