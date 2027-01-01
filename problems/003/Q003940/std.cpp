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
point t[1505];
int n, q;
int locate(point p)
{
    int cnt = 0;
    for (int i = 0; i < n; ++i)
    {
        point a = t[i], b = t[(i + 1) % n];
        if (on(a, b, p))
            return 0;
        if (a.y > b.y)
            swap(a, b);
        if (a.y <= p.y && p.y < b.y && cross(a, b, p) > 0)
            ++cnt;
    }
    return cnt % 2 ? 1 : -1;
}
int main()
{
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
        read(t[i]);
    while (q--)
    {
        point p;
        read(p);
        int k = locate(p);
        puts(k > 0 ? "IN" : k < 0 ? "OUT"
                                  : "ON");
    }
}
