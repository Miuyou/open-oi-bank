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
long long area()
{
    int n;
    cin >> n;
    point a, b;
    read(a);
    b = a;
    long long s = 0;
    for (int i = 2; i <= n; ++i)
    {
        point c;
        read(c);
        s += cross(b, c);
        b = c;
    }
    return abs(s + cross(b, a));
}
int main()
{
    int k;
    cin >> k;
    long long ans = area();
    while (k--)
        ans -= area();
    cout << ans;
}
