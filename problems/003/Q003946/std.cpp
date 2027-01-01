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
point p[30005];
long long s[30005];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        read(p[i]);
    for (int i = 2; i < n; ++i)
        s[i] = s[i - 1] + abs(cross(p[1], p[i], p[i + 1]));
    while (q--)
    {
        long long d;
        scanf("%lld", &d);
        int i = lower_bound(s + 2, s + n, d) - s;
        long long x = d - s[i - 1], y = s[i] - s[i - 1], g = gcd(x, y);
        printf("%d %lld/%lld\n", i, x / g, y / g);
    }
}
