#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
int p[N], mu[N], tot;
bool bad[N];
void sieve(int n)
{
    mu[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        if (!bad[i])
        {
            p[++tot] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= tot && p[j] <= n / i; ++j)
        {
            int v = p[j];
            bad[i * v] = true;
            if (i % v == 0)
            {
                mu[i * v] = 0;
                break;
            }
            mu[i * v] = -mu[i];
        }
    }
}
int l[200005], r[200005], a[N], b[N];
int main()
{
    int q, n = 1;
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &l[i], &r[i]);
        n = max(n, r[i]);
    }
    sieve(n);
    for (int i = 1; i <= n; ++i)
    {
        a[i] = a[i - 1] + (mu[i] == 1);
        b[i] = b[i - 1] + (mu[i] == -1);
    }
    for (int i = 1; i <= q; ++i)
    {
        int x = a[r[i]] - a[l[i] - 1], y = b[r[i]] - b[l[i] - 1];
        printf("%d %d %d\n", x, y, r[i] - l[i] + 1 - x - y);
    }
}
