#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    sieve(n);
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int ans = 0;
        while (x > 1)
        {
            int d = lp[x], c = 0, f = 0;
            while (x % d == 0)
            {
                ++c;
                x /= d;
            }
            while (y % d == 0)
            {
                ++f;
                y /= d;
            }
            if (!f)
            {
                ans = -1;
                break;
            }
            ans = max(ans, (c + f - 1) / f);
        }
        printf("%d\n", ans);
    }
}
