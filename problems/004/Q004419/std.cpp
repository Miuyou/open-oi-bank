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
point p[6005];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(p[i]);
    if (cross(p[0], p[1], p[2]) < 0)
        reverse(p, p + n);
    for (int i = 0; i < n; ++i)
        p[i + n] = p[i];
    long long ans = 0;
    for (int i = 0; i < n; ++i)
    {
        int j = i + 1, t = i + 3;
        for (int k = i + 2; k < i + n - 1; ++k)
        {
            while (j + 1 < k && cross(p[i], p[j + 1], p[k]) >= cross(p[i], p[j], p[k]))
                ++j;
            t = max(t, k + 1);
            while (t + 1 < i + n && cross(p[i], p[k], p[t + 1]) >= cross(p[i], p[k], p[t]))
                ++t;
            ans = max(ans, cross(p[i], p[j], p[k]) + cross(p[i], p[k], p[t]));
        }
    }
    cout << ans;
}
