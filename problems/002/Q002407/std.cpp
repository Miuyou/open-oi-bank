#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
const int mod = 1000000007;
int l[2010], r[2010], f[N], s[N];
int main()
{
    int n, v;
    cin >> n >> v;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    string a;
    if (n >= 2)
        cin >> a;
    for (int j = l[1]; j <= r[1]; ++j)
        f[j] = 1;
    for (int i = 2; i <= n; ++i)
    {
        for (int j = 1; j <= v; ++j)
            s[j] = (s[j - 1] + f[j]) % mod;
        int d = a[i - 2] - '0';
        for (int j = 1; j <= v; ++j)
            f[j] = (l[i] <= j && j <= r[i] ? s[j - d] : 0);
    }
    int ans = 0;
    for (int j = 1; j <= v; ++j)
        ans = (ans + f[j]) % mod;
    cout << ans;
}
