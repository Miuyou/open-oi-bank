#include <bits/stdc++.h>
using namespace std;
const int N = 2000005;
int f[N];
void init(int n, int p)
{
    f[1] = 1;
    for (int i = 2; i <= n; ++i)
        f[i] = 1LL * (p - p / i) * f[p % i] % p;
}
int main()
{
    int p, q;
    scanf("%d%d", &p, &q);
    init(p - 1, p);
    for (int i = 2; i < p; ++i)
        f[i] = (f[i] + f[i - 1]) % p;
    while (q--)
    {
        long long n;
        scanf("%lld", &n);
        printf("%lld\n", (n / p % p * f[p - 1] + f[n % p]) % p);
    }
}
