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
bool same(point a, point b)
{
    return half(a) == half(b) && cross(a, b) == 0;
}
point a[200005];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(a[i]);
    sort(a, a + n, cmp);
    n = unique(a, a + n, same) - a;
    if (n == 1)
        cout << "HALF";
    else if (n == 2 && !cross(a[0], a[1]))
        cout << "LINE";
    else
    {
        int s = 1;
        for (int i = 0; i < n; ++i)
        {
            long long k = cross(a[i], a[(i + 1) % n]);
            s = min(s, (k > 0) - (k < 0));
        }
        cout << (s < 0 ? "WEDGE" : s == 0 ? "RAY"
                                          : "ZERO");
    }
}
