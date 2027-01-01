#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int cnt[N];
bool bad[N];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++cnt[x];
        m = max(m, x);
    }
    vector<int> primes;
    for (int i = 2; i <= m; ++i)
    {
        if (!bad[i])
            primes.push_back(i);
        for (int p : primes)
        {
            if (p > m / i)
                break;
            bad[p * i] = true;
            if (i % p == 0)
                break;
        }
    }
    long long ans = 0, sum = 0;
    for (int d = 1; d <= m; ++d)
    {
        long long s = 0;
        for (int p : primes)
        {
            if (p > m / d)
                break;
            long long t = s * cnt[d * p];
            ans += t;
            sum += d * t;
            s += cnt[d * p];
        }
    }
    cout << ans << " " << sum;
}
