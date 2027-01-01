#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
const int mod = 1000000007;
int a[N], f[N];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i + n] = a[i];
    }
    for (int s = n - 2; s <= n + 1; ++s)
    {
        for (int d = 1; d <= a[s]; ++d)
        {
            if (s + d - 1 < n + 1)
                continue;
            f[s + n] = 1;
            for (int i = s + n - 1; i >= s + d; --i)
            {
                f[i] = 0;
                for (int j = 1; j <= a[i] && i + j <= s + n; ++j)
                    f[i] = (f[i] + f[i + j]) % mod;
            }
            ans = (ans + f[s + d]) % mod;
        }
    }
    cout << ans;
}
