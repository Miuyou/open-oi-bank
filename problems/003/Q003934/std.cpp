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
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(p[i]);
    long long best = LLONG_MAX;
    for (int i = 0; i < n; ++i)
    {
        long long s = abs(cross(p[(i + n - 1) % n], p[i], p[(i + 1) % n]));
        if (s < best)
            best = s, ans = i + 1;
    }
    cout << ans << " " << best;
}
