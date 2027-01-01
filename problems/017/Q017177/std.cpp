#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 1000000007;
int a[N], b[N], f[N][N], s[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    s[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int l = 1, r = n;
        for (int k = 1; k <= i; ++k)
        {
            int j = i - k + 1;
            l = max(l, a[j]);
            r = min(r, b[j]);
            if (k < l || k > r)
                continue;
            f[i][k] = (s[i - k] - f[i - k][k] + mod) % mod;
            s[i] = (s[i] + f[i][k]) % mod;
        }
    }
    cout << s[n];
}
