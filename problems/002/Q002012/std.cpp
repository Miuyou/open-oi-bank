#include <bits/stdc++.h>
using namespace std;
long long normMod(long long x, int m)
{
    x %= m;
    if (x < 0)
        x += m;
    return x;
}
int main()
{
    int m, q;
    long long a;
    cin >> m >> a >> q;
    a = normMod(a, m);
    while (q--)
    {
        int t;
        long long x;
        scanf("%d%lld", &t, &x);
        x = normMod(x, m);
        if (t == 1)
            a = (a + x) % m;
        else if (t == 2)
            a = (a + m - x) % m;
        else
            a = a * x % m;
        printf("%lld\n", a);
    }
}
