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
point p[2005];
int main()
{
    int m, n;
    point o;
    cin >> m >> n;
    read(o);
    for (int i = 0; i < m; ++i)
        read(p[i]);
    long long ans = -1;
    bool ok = true;
    while (n--)
    {
        long long a, b, c;
        scanf("%lld%lld%lld", &a, &b, &c);
        long long h = c - a * o.x - b * o.y, d = 0;
        if (h < 0)
            ok = false;
        for (int i = 0; i < m; ++i)
            d += abs(a * p[i].x + b * p[i].y);
        if (d && (ans < 0 || ans > h / d))
            ans = h / d;
    }
    if (!ok)
        cout << "NONE";
    else if (ans < 0)
        cout << "INF";
    else
        cout << ans;
}
