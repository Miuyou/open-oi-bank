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
bool operator<(point a, point b)
{
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}
int main()
{
    int n;
    long long a, b;
    cin >> n >> a >> b;
    long long best = -3000000000000000000LL;
    point l = {}, r = {};
    for (int i = 0; i < n; ++i)
    {
        point p;
        read(p);
        long long t = p.x * a + p.y * b;
        if (t > best)
            best = t, l = r = p;
        else if (t == best)
            l = min(l, p), r = max(r, p);
    }
    cout << gcd(r.x - l.x, r.y - l.y) + 1;
}
