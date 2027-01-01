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
long long w[N];
int main()
{
    int n, b;
    cin >> n >> b;
    sieve(b);
    long long cost = 0, tot = 0, l = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        w[x] += y;
        tot += y;
        cost += 1LL * (x - 1) * y;
    }
    long long best = LLONG_MAX;
    int ans = 0, cnt = 0;
    for (int p = 2; p <= b; ++p)
    {
        l += w[p - 1];
        cost += l - (tot - l);
        if (bad[p])
            continue;
        if (cost < best)
        {
            best = cost;
            ans = p;
            cnt = 1;
        }
        else if (cost == best)
            ++cnt;
    }
    cout << best << ' ' << ans << ' ' << cnt;
}
