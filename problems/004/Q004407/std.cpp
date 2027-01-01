#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
void read(point &a)
{
    scanf("%lld%lld", &a.x, &a.y);
}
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
__int128 det(hpoint a, hpoint b)
{
    return (__int128)a.x * b.y - (__int128)a.y * b.x;
}
int half(hpoint a)
{
    return a.y < 0 || (!a.y && a.x < 0);
}
bool cmp(hpoint a, hpoint b)
{
    if (half(a) != half(b))
        return half(a) < half(b);
    return det(a, b) > 0;
}
int main()
{
    long long len;
    int n;
    cin >> len >> n;
    point o;
    read(o);
    vector<wall> w = {{1, 0, len - o.x}, {-1, 0, len + o.x}, {0, 1, len - o.y}, {0, -1, len + o.y}};
    for (int i = 1; i < n; ++i)
    {
        point p;
        read(p);
        long long x = p.x - o.x, y = p.y - o.y;
        w.push_back({2 * x, 2 * y, x * x + y * y});
    }
    vector<hpoint> a;
    for (int i = 0; i < (int)w.size(); ++i)
        for (int j = 0; j < i; ++j)
        {
            hpoint p = meet(w[i], w[j]);
            if (!p.d)
                continue;
            bool ok = true;
            for (wall t : w)
                if (side(t, p) > 0)
                {
                    ok = false;
                    break;
                }
            if (ok)
                a.push_back(p);
        }
    sort(a.begin(), a.end(), cmp);
    long double ans = 0;
    hpoint u = a.back();
    for (hpoint v : a)
    {
        ans += (long double)det(u, v) / u.d / v.d;
        u = v;
    }
    printf("%.12Lf", ans / 2);
}
