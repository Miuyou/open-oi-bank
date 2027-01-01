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
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    sieve(n);
    long long ans = 0;
    for (int p = 2; p <= n / 2; ++p)
    {
        if (bad[p])
            continue;
        long long c = a[2 * p];
        if (c < 0)
        {
            cout << -1;
            return 0;
        }
        ans += c;
        for (int j = 2 * p; j <= n; j += p)
            a[j] -= c;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] != 0)
        {
            cout << -1;
            return 0;
        }
    }
    cout << ans;
}
