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
int sig[N];
void prepare(int n)
{
    sieve(n);
    powers(n);
    sig[1] = 1;
    for (int i = 2; i <= n; ++i)
        sig[i] = sig[i / lp[i]] + pw[i] * sig[i / pw[i]];
}
int a[200005];
tuple<int, int, int> key[200005];
int main()
{
    int n, v = 1;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    prepare(v);
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i], g = gcd(sig[x], x);
        key[i] = {sig[x] / g, x / g, x};
    }
    sort(key + 1, key + n + 1);
    long long ans = 0;
    for (int i = 1, j; i <= n; i = j)
    {
        j = i + 1;
        int a1 = get<0>(key[i]), b1 = get<1>(key[i]);
        while (j <= n && get<0>(key[j]) == a1 && get<1>(key[j]) == b1)
            ++j;
        ans += 1LL * (j - i) * (j - i - 1) / 2;
        for (int l = i, r; l < j; l = r)
        {
            r = l + 1;
            while (r < j && key[r] == key[l])
                ++r;
            ans -= 1LL * (r - l) * (r - l - 1) / 2;
        }
    }
    printf("%lld\n", ans);
}
