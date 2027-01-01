#include <bits/stdc++.h>
using namespace std;
struct wall
{
    long long a, b, c;
};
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
frac l, r;
bool ok = true;
void cut(long long d, long long h)
{
    if (d > 0)
        r = min(r, frac{h, d});
    else if (d < 0)
        l = max(l, frac{-h, -d});
    else if (h < 0)
        ok = false;
}
int main()
{
    int n;
    long long len;
    cin >> len >> n;
    l = {0, 1};
    r = {len, 1};
    vector<wall> a = {{0, -1, 0}}, b = {{0, 1, len}};
    while (n--)
    {
        wall t;
        scanf("%lld%lld%lld", &t.a, &t.b, &t.c);
        if (t.b < 0)
            a.push_back(t);
        else if (t.b > 0)
            b.push_back(t);
        else
            cut(t.a, t.c);
    }
    for (wall x : a)
        for (wall y : b)
            cut(x.a * y.b - y.a * x.b, x.c * y.b - y.c * x.b);
    if (!ok || r < l)
        cout << "EMPTY";
    else
    {
        print(l);
        putchar(' ');
        print(r);
    }
}
