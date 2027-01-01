#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int a, b, c, d;
        scanf("%d%d%d%d", &a, &b, &c, &d);
        int x = gcd(a, b), y = gcd(c, d);
        a /= x;
        b /= x;
        c /= y;
        d /= y;
        printf("%d %lld\n", gcd(a, c), 1LL * (b / gcd(b, d)) * d);
    }
}
