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
long long s, x, y;
void add(point a, point b)
{
    long long d = cross(a, b);
    s += d;
    x += d * (a.x + b.x);
    y += d * (a.y + b.y);
}
void print(long long a, long long b)
{
    if (b < 0)
        a = -a, b = -b;
    long long g = gcd(a, b);
    cout << a / g << "/" << b / g;
}
int main()
{
    int n;
    cin >> n;
    point a, b;
    read(a);
    b = a;
    for (int i = 2; i <= n; ++i)
    {
        point c;
        read(c);
        add(b, c);
        b = c;
    }
    add(b, a);
    print(x, 3 * s);
    cout << " ";
    print(y, 3 * s);
}
