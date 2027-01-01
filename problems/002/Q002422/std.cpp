#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const int mod = 1000000007;
int w[510], f[N];
int main()
{
    int n, b, sum = 0;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        sum += w[i];
    }
    sort(w + 1, w + n + 1);
    int ans = sum <= b;
    f[0] = 1;
    for (int i = n; i >= 1; --i)
    {
        sum -= w[i];
        int t = b - sum;
        for (int j = max(0, t - w[i] + 1); j <= t; ++j)
            ans = (ans + f[j]) % mod;
        for (int j = b; j >= w[i]; --j)
            f[j] = (f[j] + f[j - w[i]]) % mod;
    }
    cout << ans;
}
