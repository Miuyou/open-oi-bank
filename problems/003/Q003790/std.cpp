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
int f[N];
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &f[i]);
    sieve(n);
    powers(n);
    bool ok = f[1] == 1, all = ok;
    for (int i = 2; i <= n; ++i)
    {
        if (1LL * f[pw[i]] * f[i / pw[i]] % m != f[i])
            ok = false;
        if (1LL * f[lp[i]] * f[i / lp[i]] % m != f[i])
            all = false;
    }
    printf("%d\n", ok ? 1 + all : 0);
}
