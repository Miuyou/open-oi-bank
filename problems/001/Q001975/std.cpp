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
bool mark[N];
int f[N];
int main()
{
    long long l, r, d;
    cin >> l >> r >> d;
    int lim = sqrt(r);
    while (1LL * (lim + 1) * (lim + 1) <= r)
        ++lim;
    while (1LL * lim * lim > r)
        --lim;
    sieve(lim);
    for (int p = 2; p <= lim; ++p)
    {
        if (bad[p])
            continue;
        long long st = max(1LL * p * p, (l + p - 1) / p * p);
        for (long long x = st; x <= r; x += p)
            mark[x - l] = true;
    }
    if (l == 1)
        mark[0] = true;
    int best = 0;
    long long pos = 0;
    for (long long x = r; x >= l; --x)
    {
        if (mark[x - l])
            continue;
        f[x - l] = 1 + (x + d <= r ? f[x + d - l] : 0);
        if (f[x - l] >= best)
        {
            best = f[x - l];
            pos = x;
        }
    }
    cout << best << ' ' << pos;
}
