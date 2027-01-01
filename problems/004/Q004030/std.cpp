#include <bits/stdc++.h>
using namespace std;
const int K = 60;
long long c[K + 1][K + 1], n;
long long prefix(long long m, int d)
{
    long long ans = 0;
    for (int k = K - 1; k >= 0 && m; --k)
    {
        if (!(n >> k & 1))
            continue;
        if (m >= (1LL << k))
        {
            ans += c[k][d];
            m -= 1LL << k;
            continue;
        }
        for (int i = k - 1; i >= 0 && d >= 0; --i)
        {
            if (m >> i & 1)
            {
                ans += c[i][d];
                --d;
            }
        }
        break;
    }
    return ans;
}
int main()
{
    c[0][0] = 1;
    for (int i = 1; i <= K; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = c[i - 1][j] + c[i - 1][j - 1];
    }
    int q;
    cin >> n >> q;
    while (q--)
    {
        long long l, r;
        int d;
        scanf("%lld%lld%d", &l, &r, &d);
        printf("%lld\n", prefix(r, d) - prefix(l - 1, d));
    }
}
