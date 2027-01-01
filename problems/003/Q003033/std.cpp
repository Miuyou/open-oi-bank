#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        int t = 0, g = gcd(a, b);
        while (g > 1)
        {
            b /= g;
            ++t;
            g = gcd(a, b);
        }
        printf("%d\n", t);
    }
}
