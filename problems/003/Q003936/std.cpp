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
int main()
{
    int n;
    cin >> n;
    point first, a;
    read(first);
    a = first;
    long long s = 0, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        point b = first;
        if (i < n)
            read(b);
        cnt += gcd(a.x - b.x, a.y - b.y);
        s += cross(a, b);
        a = b;
    }
    cout << cnt << " " << (abs(s) - cnt + 2) / 2;
}
