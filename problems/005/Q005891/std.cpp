#include <bits/stdc++.h>
using namespace std;
const int M = 100000;
int c[M + 1];
long long sum[M + 1];
int main()
{
    int n, k;
    cin >> n >> k;
    long long ans = 0;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        int a = 1;
        long long b = 1;
        for (int p = 2; p * p <= x; ++p)
            if (x % p == 0)
            {
                int e = 0;
                while (x % p == 0)
                {
                    x /= p;
                    ++e;
                }
                e %= k;
                if (!e)
                    continue;
                for (int j = 0; j < e; ++j)
                    a *= p;
                for (int j = e; j < k && b <= M; ++j)
                    b *= p;
            }
        if (x > 1)
        {
            a *= x;
            for (int j = 1; j < k && b <= M; ++j)
                b *= x;
        }
        if (b <= M)
            ans += 1LL * i * c[b] - sum[b];
        ++c[a];
        sum[a] += i;
    }
    cout << ans;
}
