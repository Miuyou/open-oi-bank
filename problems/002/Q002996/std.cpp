#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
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
int a[200005], cnt[N];
int main()
{
    int n, d, v = 1;
    scanf("%d%d", &n, &d);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans += cnt[phi[a[i]]];
        ++cnt[phi[a[i]]];
        if (i > d)
            --cnt[phi[a[i - d]]];
    }
    printf("%lld\n", ans);
}
