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
bool cmp(wall p, wall q)
{
    if (p.a * q.c != q.a * p.c)
        return p.a * q.c < q.a * p.c;
    return p.b * q.c < q.b * p.c;
}
bool same(wall p, wall q)
{
    return p.a * q.c == q.a * p.c && p.b * q.c == q.b * p.c;
}
long long turn(wall p, wall q, wall t)
{
    return p.a * (q.b * t.c - q.c * t.b) + p.b * (q.c * t.a - q.a * t.c) + p.c * (q.a * t.b - q.b * t.a);
}
vector<wall> active(vector<wall> w)
{
    sort(w.begin(), w.end(), cmp);
    w.erase(unique(w.begin(), w.end(), same), w.end());
    vector<wall> a;
    for (int k = 0; k < 2; ++k)
    {
        int s = a.size();
        for (wall p : w)
        {
            int t = a.size();
            while (t >= s + 2 && turn(a[t - 2], a[t - 1], p) <= 0)
            {
                a.pop_back();
                --t;
            }
            a.push_back(p);
        }
        a.pop_back();
        reverse(w.begin(), w.end());
    }
    return a;
}
int main()
{
    int n, len;
    cin >> len >> n;
    auto a = active(readwalls(n, len));
    int m = a.size();
    vector<hpoint> p;
    for (int i = 0; i < m; ++i)
        p.push_back(meet(a[i], a[(i + 1) % m]));
    long double s = 0;
    hpoint u = p.back();
    for (hpoint v : p)
    {
        s += (long double)((__int128)u.x * v.y - (__int128)u.y * v.x) / u.d / v.d;
        u = v;
    }
    printf("%d %.12Lf\n", m, fabsl(s) / 2);
}
