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
    point a, b;
    read(a);
    b = a;
    __int128 s = 0;
    for (int i = 2; i <= n; ++i)
    {
        point c;
        read(c);
        s += cross(b, c);
        b = c;
    }
    s += cross(b, a);
    cout << (s > 0 ? "CCW " : "CW ") << abs((long long)s);
}
