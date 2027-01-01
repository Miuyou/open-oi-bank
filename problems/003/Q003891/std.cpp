#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long a, b, c, d;
        scanf("%lld%lld%lld%lld", &a, &b, &c, &d);
        if ((!a && !b) || (!c && !d))
        {
            puts("None");
            continue;
        }
        long long t = a * c + b * d;
        if (a * d == b * c)
            puts(t > 0 ? "Same" : "Opposite");
        else if (!t)
            puts("Right");
        else
            puts(t > 0 ? "Acute" : "Obtuse");
    }
}
