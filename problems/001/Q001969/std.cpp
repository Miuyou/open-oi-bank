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
    int l, r, m;
    cin >> l >> r >> m;
    sieve(r);
    int ans = 1 % m;
    for (int p = 2; p <= r; ++p)
    {
        if (bad[p])
            continue;
        for (long long d = p; d <= r; d *= p)
        {
            if (r / d == (l - 1) / d)
                break;
            ans = 1LL * ans * p % m;
        }
    }
    cout << ans;
}
