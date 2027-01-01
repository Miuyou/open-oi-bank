#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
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
long long a[N];
int main()
{
    long long l, r, k;
    cin >> l >> r >> k;
    int lim = sqrt(r);
    while (1LL * (lim + 1) * (lim + 1) <= r)
        ++lim;
    while (1LL * lim * lim > r)
        --lim;
    sieve(lim);
    for (long long x = l; x <= r; ++x)
        a[x - l] = x;
    for (int p = 2; p <= lim && p <= k; ++p)
    {
        if (bad[p])
            continue;
        for (long long x = (l + p - 1) / p * p; x <= r; x += p)
            while (a[x - l] % p == 0)
                a[x - l] /= p;
    }
    int cnt = 0;
    long long sum = 0;
    for (long long x = l; x <= r; ++x)
    {
        if (a[x - l] > k)
            continue;
        ++cnt;
        sum += x;
    }
    cout << cnt << ' ' << sum;
}
