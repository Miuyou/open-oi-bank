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
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
point p[200005];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        read(p[i]);
    long long s = cross(p[n], p[1]);
    for (int i = 1; i < n; ++i)
        s += cross(p[i], p[i + 1]);
    while (q--)
    {
        int i;
        point u;
        scanf("%d", &i);
        read(u);
        point a = p[i == 1 ? n : i - 1], b = p[i == n ? 1 : i + 1];
        s -= cross(a, p[i]) + cross(p[i], b);
        s += cross(a, u) + cross(u, b);
        p[i] = u;
        printf("%lld\n", abs(s));
    }
}
