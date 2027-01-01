#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        int a, b, t;
        scanf("%d%d%d", &a, &b, &t);
        if (t > a + b || t % gcd(a, b))
            puts("-1");
        else
            printf("%d\n", (t > 0) + (t > max(a, b)));
    }
}
