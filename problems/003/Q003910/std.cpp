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
int half(point a)
{
    return a.y < 0 || (!a.y && a.x < 0);
}
bool cmp(point a, point b)
{
    if (half(a) != half(b))
        return half(a) < half(b);
    return a.x * b.y > a.y * b.x;
}
point p[200005];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
        read(p[i]);
    sort(p, p + n, cmp);
    while (q--)
    {
        point a, b;
        read(a), read(b);
        int l = upper_bound(p, p + n, a, cmp) - p;
        int r = upper_bound(p, p + n, b, cmp) - p;
        printf("%d\n", r - l + (cmp(b, a) ? n : 0));
    }
}
