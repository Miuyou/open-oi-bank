#include <bits/stdc++.h>
using namespace std;
const int N = 1000005, Q = 200005;
int phi[N];
void sieve(int n)
{
    for (int i = 1; i <= n; ++i)
        phi[i] = i;
    for (int i = 2; i <= n; ++i)
        if (phi[i] == i)
            for (int j = i; j <= n; j += i)
                phi[j] -= phi[j] / i;
}
int l[Q], r[Q];
long long sum[N];
int main()
{
    int q, v = 1;
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &l[i], &r[i]);
        v = max(v, r[i]);
    }
    sieve(v);
    sum[1] = 2;
    for (int i = 2; i <= v; ++i)
        sum[i] = sum[i - 1] + phi[i];
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", sum[r[i]] - sum[l[i] - 1]);
}
