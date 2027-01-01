#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int p[20], need[20], cnt[20], e[N][20], sum[N], d;
bool ok()
{
    for (int i = 0; i < d; ++i)
    {
        if (cnt[i] < need[i])
            return false;
    }
    return true;
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 2; i <= k / i; ++i)
    {
        if (k % i)
            continue;
        p[d] = i;
        while (k % i == 0)
        {
            k /= i;
            ++need[d];
        }
        ++d;
    }
    if (k > 1)
    {
        p[d] = k;
        need[d++] = 1;
    }
    int l = 1, ans = 0;
    sum[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        for (int j = 0; j < d; ++j)
        {
            while (x % p[j] == 0)
            {
                x /= p[j];
                ++e[i][j];
            }
            cnt[j] += e[i][j];
        }
        while (l <= i && ok())
        {
            for (int j = 0; j < d; ++j)
                cnt[j] -= e[l][j];
            ++l;
        }
        ans = l == 1 ? 0 : sum[l - 2];
        sum[i] = (sum[i - 1] + ans) % mod;
    }
    cout << ans;
}
