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
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
long long dot(point a, point b, point c)
{
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
bool same(point a, point b)
{
    return a.x == b.x && a.y == b.y;
}
point p[2005];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(p[i]);
    bool all = true;
    for (int i = 1; i < n; ++i)
    {
        if (same(p[0], p[i]))
            continue;
        all = false;
        bool l = false, r = false, between = false;
        for (int j = 1; j < n; ++j)
        {
            long long t = cross(p[0], p[i], p[j]);
            if (t > 0)
                l = true;
            else if (t < 0)
                r = true;
            else if (dot(p[0], p[i], p[j]) < 0)
                between = true;
        }
        if (!l || !r)
        {
            cout << (between ? "EDGE" : "VERTEX");
            return 0;
        }
    }
    cout << (all ? "VERTEX" : "INSIDE");
}
