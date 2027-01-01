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
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    sieve(n);
    int ans = 1 % m;
    for (int p = 2; p <= n; ++p)
    {
        if (bad[p])
            continue;
        for (long long d = p; d <= n; d *= p)
        {
            if (n / d > k / d + (n - k) / d)
                ans = 1LL * ans * p % m;
        }
    }
    cout << ans;
}
