#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long a, b, c, d, x, y;
        scanf("%lld%lld%lld%lld%lld%lld", &a, &b, &c, &d, &x, &y);
        a -= x, b -= y, c -= x, d -= y;
        if ((!a && !b) || (!c && !d))
            puts("End");
        else if (a * d == b * c && a * c + b * d < 0)
            puts("Inside");
        else
            puts("Outside");
    }
}
