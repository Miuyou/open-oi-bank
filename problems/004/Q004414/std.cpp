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
point a[200005];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 0; i < n; ++i)
        read(a[i]);
    long long ans = LLONG_MAX;
    for (int i = 0; i < n; ++i)
        ans = min(ans, abs(cross(a[i], a[(i + k) % n], a[(i + 2 * k) % n])));
    cout << ans;
}
