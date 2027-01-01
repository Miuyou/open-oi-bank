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
        int k = i + 2;
        for (int j = i + 1; j < i + n - 1; ++j)
        {
            k = max(k, j + 1);
            while (k + 1 < i + n && cross(p[i], p[j], p[k + 1]) >= cross(p[i], p[j], p[k]))
                ++k;
            ans = max(ans, cross(p[i], p[j], p[k]));
        }
    }
    cout << ans;
}
