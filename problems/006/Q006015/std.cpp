#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int c[200010];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++c[x % k];
    }
    int cnt = 0;
    long long ans = 1;
    for (int i = 0; i <= k / 2; ++i)
    {
        int x = c[i], y = c[(k - i) % k];
        if (i == 0 || 2 * i == k)
        {
            cnt += x / 2;
            for (int j = x % 2 ? x : x - 1; j > 0; j -= 2)
                ans = ans * j % mod;
        }
        else
        {
            if (x > y)
                swap(x, y);
            cnt += x;
            for (int j = 0; j < x; ++j)
                ans = ans * (y - j) % mod;
        }
    }
    cout << cnt << " " << ans;
}
