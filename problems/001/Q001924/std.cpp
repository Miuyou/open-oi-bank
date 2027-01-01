#include <bits/stdc++.h>
using namespace std;
long long prime[45];
int cnt[45];
int main()
{
    long long n;
    cin >> n;
    int k = 0;
    for (long long p = 2; p <= n / p; ++p)
    {
        if (n % p)
            continue;
        prime[++k] = p;
        while (n % p == 0)
        {
            ++cnt[k];
            n /= p;
        }
    }
    if (n > 1)
    {
        prime[++k] = n;
        cnt[k] = 1;
    }
    cout << k;
    for (int i = 1; i <= k; ++i)
        cout << ' ' << prime[i] << ' ' << cnt[i];
}
