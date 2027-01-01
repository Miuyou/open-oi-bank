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
bool on(point a, point b, point p)
{
    return cross(a, b, p) == 0 && dot(p, a, b) <= 0;
}
int sgn(long long x)
{
    return (x > 0) - (x < 0);
}
bool cut(point a, point b, point c, point d)
{
    return sgn(cross(a, b, c)) * sgn(cross(a, b, d)) < 0 && sgn(cross(c, d, a)) * sgn(cross(c, d, b)) < 0;
}
bool hit(point a, point b, point c, point d)
{
    if (on(a, b, c) || on(a, b, d) || on(c, d, a) || on(c, d, b))
        return true;
    return cut(a, b, c, d);
}
point p[3005];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        read(p[i]);
    for (int i = 2; i < n; ++i)
    {
        if (!cross(p[i], p[i - 1], p[i + 1]) && dot(p[i], p[i - 1], p[i + 1]) > 0)
        {
            cout << i;
            return 0;
        }
        for (int j = 1; j + 1 < i; ++j)
        {
            if (hit(p[i], p[i + 1], p[j], p[j + 1]))
            {
                cout << i;
                return 0;
            }
        }
    }
    cout << 0;
}
