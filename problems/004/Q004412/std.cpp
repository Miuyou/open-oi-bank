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
long long dis(point a, point b)
{
    long long x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}
point p[200005];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(p[i]);
    if (cross(p[0], p[1], p[2]) < 0)
        reverse(p, p + n);
    long long ans = 0;
    for (int i = 0, j = 1; i < n; ++i)
    {
        point a = p[i], b = p[(i + 1) % n];
        while (cross(a, b, p[(j + 1) % n]) > cross(a, b, p[j]))
            j = (j + 1) % n;
        ans = max(ans, max(dis(a, p[j]), dis(b, p[j])));
        int k = (j + 1) % n;
        if (cross(a, b, p[k]) == cross(a, b, p[j]))
            ans = max(ans, max(dis(a, p[k]), dis(b, p[k])));
    }
    cout << ans;
}
