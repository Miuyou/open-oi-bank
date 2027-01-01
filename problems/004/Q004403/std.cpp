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
int main()
{
    int n, len;
    cin >> len >> n;
    auto w = readwalls(n, len);
    set<array<long long, 3>> ans;
    for (int i = 0; i < (int)w.size(); ++i)
        for (int j = 0; j < i; ++j)
        {
            hpoint p = meet(w[i], w[j]);
            if (p.d == 0)
                continue;
            bool ok = true;
            for (wall t : w)
                if (side(t, p) > 0)
                {
                    ok = false;
                    break;
                }
            if (!ok)
                continue;
            long long g = gcd(gcd(p.x, p.y), p.d);
            ans.insert({p.x / g, p.y / g, p.d / g});
        }
    cout << ans.size();
}
