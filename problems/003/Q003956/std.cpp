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
int h;
long double area(point a, point b)
{
    if (a.x == b.x)
        return 0;
    int k = 1;
    if (a.x < b.x)
        k = -1;
    else
        swap(a, b);
    long long d = b.x - a.x, w = max(0LL, min((long long)h, b.x) - a.x);
    return k * w * (2 * a.y * d + (b.y - a.y) * w) / (2.0L * d);
}
int main()
{
    int n;
    cin >> n >> h;
    point a, p;
    read(a);
    p = a;
    long double ans = 0;
    for (int i = 1; i < n; ++i)
    {
        point q;
        read(q);
        ans += area(p, q);
        p = q;
    }
    printf("%.12Lf", fabsl(ans + area(p, a)));
}
