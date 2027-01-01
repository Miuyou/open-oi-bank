#include <bits/stdc++.h>
using namespace std;
long long sq(long long x)
{
    return x * x;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int l, b, r, t, x, y, d;
        scanf("%d%d%d%d%d%d%d", &l, &b, &r, &t, &x, &y, &d);
        long long nearDis = sq(max({0, l - x, x - r})) + sq(max({0, b - y, y - t}));
        long long farDis = sq(max(abs(l - x), abs(x - r))) + sq(max(abs(b - y), abs(y - t)));
        if (nearDis > sq(d))
            printf("0\n");
        else if (farDis <= sq(d))
            printf("2\n");
        else
            printf("1\n");
    }
}
