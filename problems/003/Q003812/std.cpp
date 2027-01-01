#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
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
int a[200005], e[N], ans[N], two, five;
void add(int x, int d)
{
    while (x % 2 == 0)
    {
        x /= 2;
        two += d;
    }
    while (x % 5 == 0)
    {
        x /= 5;
        five += d;
    }
}
int main()
{
    int n = 1, q;
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &a[i]);
        n = max(n, a[i]);
    }
    sieve(n);
    for (int i = 2; i <= n; ++i)
    {
        int x = i;
        while (x > 1)
        {
            int d = lp[x];
            add(e[d] + 1, -1);
            ++e[d];
            add(e[d] + 1, 1);
            x /= d;
        }
        ans[i] = min(two, five);
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[a[i]]);
}
