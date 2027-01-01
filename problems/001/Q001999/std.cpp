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
char s[N];
long long f[N];
int main()
{
    int n, q;
    scanf("%d%d%s", &n, &q, s + 1);
    sieve(n);
    f[1] = s[1] == '0';
    for (int i = 2; i <= n; ++i)
    {
        if (s[i] == '1')
            continue;
        for (int x = i; x > 1;)
        {
            int d = lp[x];
            f[i] += f[i / d];
            while (x % d == 0)
                x /= d;
        }
    }
    while (q--)
    {
        int x;
        scanf("%d", &x);
        printf("%lld\n", f[x]);
    }
}
