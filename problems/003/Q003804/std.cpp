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
int pw[N];
void powers(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        int x = i / lp[i];
        pw[i] = lp[i];
        if (lp[x] == lp[i])
            pw[i] *= pw[x];
    }
}
int a[200005], f[N];
bool odd[N];
int main()
{
    int q, n = 1;
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &a[i]);
        n = max(n, a[i]);
    }
    sieve(n);
    powers(n);
    f[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        int x = i / lp[i];
        if (i == pw[i])
        {
            odd[i] = !odd[x];
            f[i] = f[x] + (odd[i] ? 0 : i - x);
        }
        else
            f[i] = f[pw[i]] * f[i / pw[i]];
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", f[a[i]]);
}
