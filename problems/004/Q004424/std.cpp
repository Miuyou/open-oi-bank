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
long long dot(point a, point b, point c)
{
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
point p[10005];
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
    long long a = 0, b = 0;
    for (int i = 0; i < n; ++i)
    {
        int k = i + 2;
        for (int j = i + 1; j < i + n - 1; ++j)
        {
            k = max(k, j + 1);
            while (k < i + n && dot(p[i], p[j], p[k]) > 0)
                ++k;
            int t = k;
            if (t < i + n && dot(p[i], p[j], p[t]) == 0)
                ++a, ++t;
            b += i + n - t;
        }
    }
    long long all = 1LL * n * (n - 1) * (n - 2) / 6;
    cout << all - a - b << ' ' << a << ' ' << b;
}
