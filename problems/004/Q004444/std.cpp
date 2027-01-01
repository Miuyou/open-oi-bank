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
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
point a[200005];
int main()
{
    int n, m, k = 0, j = 1;
    long long d, ans = 0;
    cin >> n >> m >> d;
    while (m--)
    {
        point p;
        read(p);
        if (p.x < d)
            a[++k] = p;
    }
    while (n--)
    {
        point p;
        read(p);
        if (p.x <= -d)
            continue;
        while (j <= k && a[j].y <= p.y - d)
            ++j;
        for (int i = j; i <= k && a[i].y < p.y + d; ++i)
            if (dis(p, a[i]) < d * d)
                ++ans;
    }
    cout << ans << '\n';
}
