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
long long cross(point a, point b)
{
    return a.x * b.y - a.y * b.x;
}
struct chain
{
    int top;
    point p[200005];
    __int128 sum;
    void add(point a, int k)
    {
        while (top >= 2 && k * cross(p[top - 1], p[top], a) <= 0)
        {
            sum -= cross(p[top - 1], p[top]);
            --top;
        }
        if (top)
            sum += cross(p[top], a);
        p[++top] = a;
    }
};
chain low, high;
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        point a;
        read(a);
        low.add(a, 1);
        high.add(a, -1);
        printf("%lld\n", (long long)(low.sum - high.sum));
    }
}
