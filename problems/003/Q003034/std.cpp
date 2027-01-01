#include <bits/stdc++.h>
using namespace std;
int p[35], d[35], tot;
int main()
{
    int m, q;
    cin >> m >> q;
    for (int i = 2; i <= m / i; ++i)
    {
        if (m % i)
            continue;
        p[++tot] = i;
        d[tot] = 1;
        while (m % i == 0)
        {
            d[tot] *= i;
            m /= i;
        }
    }
    if (m > 1)
    {
        p[++tot] = m;
        d[tot] = m;
    }
    while (q--)
    {
        int a, l, r, t = 1;
        scanf("%d%d%d", &a, &l, &r);
        for (int i = 1; i <= tot; ++i)
            if (a % p[i] == 0)
                t *= d[i];
        printf("%d\n", r / t - l / t + (l % t == 0));
    }
}
