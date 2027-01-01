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
__int128 sq(point a, point b)
{
    __int128 x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        point p, a, b;
        read(p);
        read(a);
        read(b);
        __int128 x = sq(p, a), y = sq(p, b);
        long double ans = 0;
        if (x != y)
            ans = (long double)(x - y) / (sqrtl(x) + sqrtl(y));
        printf("%.15Lf\n", ans);
    }
}
