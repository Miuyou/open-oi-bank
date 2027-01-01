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
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(a[i]);
    for (int i = 0, j = 1; i < n; ++i)
    {
        point p = a[i], q = a[(i + 1) % n];
        while (cross(p, q, a[(j + 1) % n]) > cross(p, q, a[j]))
            j = (j + 1) % n;
        long long s = cross(p, q, a[j]);
        int k = (j + 1) % n;
        int id = cross(p, q, a[k]) == s ? min(j, k) : j;
        printf("%lld %d\n", s, id + 1);
    }
}
