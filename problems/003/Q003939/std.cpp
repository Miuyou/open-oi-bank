#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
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
bool cmp(point a, point b)
{
    return cross(a, b) > 0;
}
point p[200005];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        read(p[i]);
    sort(p, p + n, cmp);
    point sum = {0, 0};
    long long ans = 0;
    for (int i = 0; i < n; ++i)
    {
        ans = (ans + cross(sum, p[i])) % mod;
        sum.x += p[i].x;
        sum.y += p[i].y;
    }
    cout << ans;
}
