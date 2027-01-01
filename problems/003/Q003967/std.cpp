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
bool operator<(point a, point b)
{
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}
bool operator==(point a, point b)
{
    return a.x == b.x && a.y == b.y;
}
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
vector<point> hull(vector<point> a)
{
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    if (a.size() <= 1)
        return a;
    vector<point> b;
    for (int k = 0; k < 2; ++k)
    {
        int s = b.size();
        for (point p : a)
        {
            int t = b.size();
            while (t >= s + 2 && cross(b[t - 2], b[t - 1], p) <= 0)
            {
                b.pop_back();
                --t;
            }
            b.push_back(p);
        }
        b.pop_back();
        reverse(a.begin(), a.end());
    }
    return b;
}
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
int main()
{
    int n;
    long long r;
    cin >> n >> r;
    vector<point> a(n);
    for (point &p : a)
        read(p);
    auto b = hull(a);
    long double ans = 2 * acosl(-1.0L) * r;
    point u = b.back();
    for (point v : b)
    {
        ans += sqrtl(dis(u, v));
        u = v;
    }
    printf("%.12Lf", ans);
}
