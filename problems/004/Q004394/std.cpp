#include <bits/stdc++.h>
using namespace std;
long long down(long long a, long long b)
{
    return a / b - (a % b < 0);
}
long long lx, rx, ly, ry;
void cut(long long a, long long c, long long &l, long long &r)
{
    if (a > 0)
        r = min(r, down(c, a));
    else
        l = max(l, -down(c, -a));
}
int main()
{
    int n;
    long long len;
    cin >> len >> n;
    lx = ly = -len;
    rx = ry = len;
    while (n--)
    {
        long long a, b, c;
        scanf("%lld%lld%lld", &a, &b, &c);
        if (a)
            cut(a, c, lx, rx);
        else
            cut(b, c, ly, ry);
        printf("%lld\n", max(0LL, rx - lx + 1) * max(0LL, ry - ly + 1));
    }
}
