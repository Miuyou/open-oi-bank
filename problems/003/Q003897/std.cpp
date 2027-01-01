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
int sgn(long long x)
{
    return (x > 0) - (x < 0);
}
bool cut(point a, point b, point c, point d)
{
    return sgn(cross(a, b, c)) * sgn(cross(a, b, d)) < 0 && sgn(cross(c, d, a)) * sgn(cross(c, d, b)) < 0;
}
point a[3005], b[3005];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        read(a[i]);
        read(b[i]);
        for (int j = 1; j < i; ++j)
        {
            if (cut(a[i], b[i], a[j], b[j]))
                ++ans;
        }
    }
    cout << ans;
}
