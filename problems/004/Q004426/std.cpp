#include <bits/stdc++.h>
using namespace std;
struct point
{
    long long x, y;
};
long long number()
{
    char s[24];
    scanf("%23s", s);
    int i = s[0] == '-', k = 0;
    long long x = 0;
    while (s[i] && s[i] != '.')
        x = x * 10 + s[i++] - '0';
    if (s[i])
        ++i;
    while (s[i])
    {
        x = x * 10 + s[i++] - '0';
        ++k;
    }
    while (k++ < 6)
        x *= 10;
    return s[0] == '-' ? -x : x;
}
long long cross(point a, point b, point c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
long long dot(point a, point b, point c)
{
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        point a = {number(), number()}, b = {number(), number()}, c = {number(), number()};
        if (!cross(a, b, c))
        {
            puts("FLAT");
            continue;
        }
        long long t = min({dot(a, b, c), dot(b, a, c), dot(c, a, b)});
        puts(t < 0 ? "OBTUSE" : t == 0 ? "RIGHT"
                                       : "ACUTE");
    }
}
