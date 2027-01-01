#include <bits/stdc++.h>
using namespace std;
const int N = 85;
struct line
{
    long long a, b, c;
} a[N];
struct point
{
    long long x, y, d;
} v[N * N], u[N * 2];
int n, s, t;
bool check(long long x, long long y, long long d)
{
    for (int i = 1; i <= n; ++i)
        if (a[i].a * x + a[i].b * y > a[i].c * d)
            return 0;
    return 1;
}
void init()
{
    a[++n] = {-1, 0, 0};
    a[++n] = {0, -1, 0};
    for (int i = 1; i <= n; ++i)
    {
        auto [x, y, z] = a[i];
        if (check(y, -x, 0))
            u[++t] = {y, -x, 0};
        if (check(-y, x, 0))
            u[++t] = {-y, x, 0};
        for (int j = 1; j < i; ++j)
        {
            auto [b, c, d] = a[j];
            long long w = x * c - y * b, p = z * c - y * d, q = x * d - z * b;
            if (!w)
                continue;
            if (w < 0)
            {
                w = -w;
                p = -p;
                q = -q;
            }
            if (check(p, q, w))
                v[++s] = {p, q, w};
        }
    }
}
void work(long long p, long long q)
{
    if (!s)
    {
        cout << "EMPTY\n";
        return;
    }
    for (int i = 1; i <= t; ++i)
    {
        if (p * u[i].x + q * u[i].y > 0)
        {
            cout << "INF\n";
            return;
        }
    }
    long long x = p * v[1].x + q * v[1].y, y = v[1].d;
    for (int i = 2; i <= s; ++i)
    {
        long long z = p * v[i].x + q * v[i].y;
        if (z * y > x * v[i].d)
        {
            x = z;
            y = v[i].d;
        }
    }
    long long g = gcd(abs(x), y);
    cout << x / g << " " << y / g << "\n";
}
int main()
{
    int m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].a >> a[i].b >> a[i].c;
    init();
    while (m--)
    {
        int p, q;
        cin >> p >> q;
        work(p, q);
    }
}
