#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
bool st[N];
int p[N], tot;
void init(int n)
{
    for (int i = 2; i <= n; ++i)
        if (!st[i])
        {
            p[++tot] = i;
            if (i <= n / i)
                for (int j = i * i; j <= n; j += i)
                    st[j] = 1;
        }
}
long long a[100010], mod;
map<long long, int> cnt;
long long power(long long x, long long k)
{
    long long v = 1;
    x %= mod;
    while (k)
    {
        if (k & 1)
            v = v * x % mod;
        x = x * x % mod;
        k >>= 1;
    }
    return v;
}
int main()
{
    long long n;
    int k;
    cin >> n >> k >> mod;
    int b = sqrt(n);
    while (1LL * (b + 1) * (b + 1) <= n)
        ++b;
    while (1LL * b * b > n)
        --b;
    init(max(b, k));
    long long l = n - k + 1;
    for (int i = 0; i < k; ++i)
        a[i] = l + i;
    for (int i = 1; i <= tot; ++i)
    {
        int t = p[i], s = 0;
        for (long long j = (l + t - 1) / t * t; j <= n; j += t)
            while (a[j - l] % t == 0)
            {
                a[j - l] /= t;
                s++;
            }
        for (int x = k / t; x; x /= t)
            s -= x;
        if (s)
            cnt[t] = s;
    }
    for (int i = 0; i < k; ++i)
        if (a[i] > 1)
            cnt[a[i]]++;
    long long ans = 1, d = 1;
    for (auto [x, e] : cnt)
    {
        if (x == mod)
        {
            puts("0");
            return 0;
        }
        long long t = 1LL * e * (e + 1) / 2 % (mod - 1);
        ans = power(ans, e + 1) * power(x, t * d % (mod - 1)) % mod;
        d = d * (e + 1) % (mod - 1);
    }
    cout << ans;
}
