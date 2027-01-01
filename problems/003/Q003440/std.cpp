#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[3005], sum[3005];
char s[3005];
int main()
{
    int n;
    cin >> n >> (s + 1);
    f[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        for (int j = 1; j < i; ++j)
            sum[j] = (sum[j - 1] + f[j]) % mod;
        for (int j = 1; j <= i; ++j)
        {
            if (s[i - 1] == '<')
                f[j] = sum[j - 1];
            else if (s[i - 1] == '>')
                f[j] = (sum[i - 1] - sum[j - 1] + mod) % mod;
            else
                f[j] = sum[i - 1];
        }
    }
    int ans = 0;
    for (int j = 1; j <= n; ++j)
        ans = (ans + f[j]) % mod;
    cout << ans;
}
