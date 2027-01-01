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
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
point a[200005];
int main()
{
    int n;
    point p;
    cin >> n;
    read(p);
    for (int i = 0; i < n; ++i)
        read(a[i]);
    __int128 s = 0;
    for (int i = 0; i < n; ++i)
        s += cross(a[i], a[(i + 1) % n]);
    if (s < 0)
        reverse(a, a + n);
    long long ans = 0;
    for (int i = 0; i < n; ++i)
        ans += max(0LL, -cross(a[i], a[(i + 1) % n], p));
    cout << ans;
}
