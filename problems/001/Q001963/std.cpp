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
int cnt[N], f[N];
int main()
{
    int n, v = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++cnt[x];
        v = max(v, x);
    }
    sieve(v);
    for (int p = 2; p <= v; ++p)
    {
        if (bad[p])
            continue;
        for (int x = p; x <= v; x += p)
            f[x / p] += cnt[x];
    }
    int pos = 0;
    for (int i = 1; i <= v; ++i)
        if (f[i] > f[pos])
            pos = i;
    cout << f[pos] << ' ' << pos;
}
