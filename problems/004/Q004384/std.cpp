#include <bits/stdc++.h>
using namespace std;
const int N = 50005;
int n, k, q[N];
long long l[N], r[N], b[N], t;
long long val(int i, long long x)
{
    return b[i] - 2 * l[i] * x;
}
bool bad(int i, int j, int h)
{
    return (__int128)(b[j] - b[i]) * (l[h] - l[j]) >= (__int128)(b[h] - b[j]) * (l[j] - l[i]);
}
long long solve(long long x)
{
    int u = 0, v = 0;
    long long f = 0;
    for (int i = 1; i <= n; ++i)
    {
        b[i] = f + t * l[i] * l[i];
        while (u + 1 < v && bad(q[v - 2], q[v - 1], i))
            --v;
        q[v++] = i;
        long long y = t * r[i];
        while (u + 1 < v && val(q[u + 1], y) <= val(q[u], y))
            ++u;
        f = val(q[u], y) + t * (r[i] * r[i] + x) - 1;
    }
    return f;
}
int main()
{
    cin >> n >> k;
    t = n + 1;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    long long w = r[n] - l[1], x = 0, y = w * w + 1;
    while (x < y)
    {
        long long m = x + (y - x + 1) / 2;
        long long f = solve(m);
        if ((t - f % t) % t >= k)
            x = m;
        else
            y = m - 1;
    }
    long long f = solve(x), cnt = (t - f % t) % t;
    cout << (f + cnt) / t - k * x;
}
