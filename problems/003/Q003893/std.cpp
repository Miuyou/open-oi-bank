#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long a, b, c, d;
    cin >> n >> a >> b >> c >> d;
    long long u = c - a, v = d - b, len = u * u + v * v;
    while (n--)
    {
        long long x, y;
        scanf("%lld%lld", &x, &y);
        long long h = (x - a) * u + (y - b) * v;
        if (h < 0)
            puts("Before");
        else if (h > len)
            puts("After");
        else
            puts("On");
    }
}
