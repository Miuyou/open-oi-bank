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
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
long long value(point a, point b)
{
    return a.x * b.x + a.y * b.y;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        point u, v;
        long long p, d;
        read(u);
        read(v);
        scanf("%lld%lld", &p, &d);
        long long a = value(u, u), b = value(v, v), h = cross(u, v);
        if (!a || !b)
            puts("INVALID");
        else if ((__int128)h * h * d * d > (__int128)a * b * p * p)
            puts("MISS");
        else
            puts(value(u, v) > 0 ? "SAME" : "BACK");
    }
}
