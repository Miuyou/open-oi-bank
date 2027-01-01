#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
bool bad[N];
void sieve(int n)
{
    bad[0] = bad[1] = true;
    for (int i = 2; i <= n / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= n; j += i)
            bad[j] = true;
    }
}
int a[200005], f[N];
int main()
{
    int q, m, n = 1;
    scanf("%d%d", &q, &m);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &a[i]);
        n = max(n, a[i]);
    }
    sieve(n);
    f[1] = 1 % m;
    for (int i = 2; i <= n; ++i)
        f[i] = 1LL * f[i - 1] * (bad[i] ? i : i - 1) % m;
    for (int i = 1; i <= q; ++i)
        printf("%d\n", f[a[i]]);
}
