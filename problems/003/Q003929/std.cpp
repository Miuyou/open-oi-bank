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
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        point a, b, c;
        read(a), read(b), read(c);
        long long d = cross(a, b, c);
        if (d < 0)
            putchar('-'), d = -d;
        printf("%lld.%d\n", d / 2, int(d % 2) * 5);
    }
}
