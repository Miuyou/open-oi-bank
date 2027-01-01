#include <bits/stdc++.h>
using namespace std;
struct wall
{
    long long a, b, c;
};
struct hpoint
{
    long long x, y, d;
};
long long side(wall w, hpoint p)
{
    return w.a * p.x + w.b * p.y - w.c * p.d;
}
hpoint meet(wall u, wall v)
{
    long long x = u.c * v.b - u.b * v.c, y = u.a * v.c - u.c * v.a, d = u.a * v.b - u.b * v.a;
    if (d < 0)
        x = -x, y = -y, d = -d;
    return {x, y, d};
}
vector<wall> readwalls(int n, long long len)
{
    vector<wall> w = {{1, 0, len}, {-1, 0, len}, {0, 1, len}, {0, -1, len}};
    while (n--)
    {
        wall t;
        scanf("%lld%lld%lld", &t.a, &t.b, &t.c);
        w.push_back(t);
    }
    return w;
}
struct frac
{
    long long a, b;
};
bool operator<(frac x, frac y)
{
    return (__int128)x.a * y.b < (__int128)y.a * x.b;
}
void print(frac x)
{
    long long g = gcd(x.a, x.b);
    printf("%lld/%lld", x.a / g, x.b / g);
}
vector<wall> w;
frac l, r;
bool ok;
void check(hpoint p)
{
    if (!p.d)
        return;
    for (wall t : w)
        if (side(t, p) > 0)
            return;
    frac s = {p.x * p.x + p.y * p.y, p.d * p.d};
    if (!ok)
        l = r = s;
    else
        l = min(l, s), r = max(r, s);
    ok = true;
}
int main()
{
    int n, len;
    cin >> len >> n;
    w = readwalls(n, len);
    check({0, 0, 1});
    for (int i = 0; i < (int)w.size(); ++i)
    {
        wall t = w[i];
        check({t.a * t.c, t.b * t.c, t.a * t.a + t.b * t.b});
        for (int j = 0; j < i; ++j)
            check(meet(t, w[j]));
    }
    if (!ok)
        cout << "EMPTY";
    else
    {
        print(l);
        putchar(' ');
        print(r);
    }
}
