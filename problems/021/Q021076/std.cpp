#include <bits/stdc++.h>
using namespace std;
struct gap
{
    long long a, b, d;
};
int sign(long long x)
{
    return (x > 0) - (x < 0);
}
int check(long long a, long long b, long long d)
{
    if (!d || !b)
        return sign(a);
    if (!a || sign(a) == sign(b))
        return sign(b);
    return sign(a) * sign(a * a - b * b * d);
}
int cmp(gap x, gap y)
{
    long long c = x.a - y.a;
    int u = check(c, x.b, x.d), v = check(0, y.b, y.d);
    if (u != v)
        return u < v ? -1 : 1;
    if (!u)
        return 0;
    long long a = c * c + x.b * x.b * x.d - y.b * y.b * y.d;
    return u * check(a, 2 * c * x.b, x.d);
}
gap read()
{
    long long x, y, a, u, v, b;
    cin >> x >> y >> a >> u >> v >> b;
    long long d = (x - u) * (x - u) + (y - v) * (y - v), h = abs(a - b);
    if (d > (a + b) * (a + b))
        return {-a - b, 1, d};
    if (d < h * h)
        return {h, -1, d};
    return {};
}
int main()
{
    int n, id = 1, cnt = 1;
    cin >> n;
    gap best = read();
    for (int i = 2; i <= n; ++i)
    {
        gap t = read();
        int k = cmp(t, best);
        if (k < 0)
        {
            best = t;
            id = i;
            cnt = 1;
        }
        else if (!k)
            ++cnt;
    }
    cout << id << " " << cnt << "\n";
}
