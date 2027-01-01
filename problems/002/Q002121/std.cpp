#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int cnt[20][2];
long long sum[20][2];
int main()
{
    int n, p = 0;
    cin >> n;
    for (int j = 0; j < 20; ++j)
        cnt[j][0] = 1;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        p ^= x;
        for (int j = 0; j < 20; ++j)
        {
            int b = (p >> j) & 1;
            long long len = 1LL * i * cnt[j][b ^ 1] - sum[j][b ^ 1];
            ans = (ans + len % mod * (1 << j)) % mod;
            ++cnt[j][b];
            sum[j][b] += i;
        }
    }
    cout << ans;
}
