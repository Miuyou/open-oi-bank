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
        int x, k;
        scanf("%d%d", &x, &k);
        while (x > 1 && k > 1)
        {
            x /= lp[x];
            --k;
        }
        printf("%d\n", x == 1 ? -1 : lp[x]);
    }
}
