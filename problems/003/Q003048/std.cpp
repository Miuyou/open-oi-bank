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
        int y, ans = 1;
        scanf("%d", &y);
        for (int i = 1; i <= tot; ++i)
        {
            int v = y % d[i], c = d[i] / p[i];
            if (v == 0)
                ans *= c;
            else if (v == 1)
                ans *= d[i] - c;
            else
            {
                ans = 0;
                break;
            }
        }
        printf("%d\n", ans);
    }
}
