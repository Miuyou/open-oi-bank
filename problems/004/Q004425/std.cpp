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
point p[200005];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(p[i]);
    if (cross(p[0], p[1], p[2]) < 0)
        reverse(p, p + n);
    int cnt = 0;
    for (int i = 0, j = 1; i < n; ++i)
    {
        int k = (i + 1) % n;
        while (cross(p[i], p[k], p[(j + 1) % n]) > cross(p[i], p[k], p[j]))
            j = (j + 1) % n;
        if (cross(p[i], p[k], p[(j + 1) % n]) == cross(p[i], p[k], p[j]))
            ++cnt;
    }
    cout << n + cnt / 2;
}
