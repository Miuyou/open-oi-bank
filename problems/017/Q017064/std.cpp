#include <bits/stdc++.h>
using namespace std;
const int N = 4010, mod = 1000000007;
int f[N], s[N];
int main()
{
    int n, m;
    cin >> n >> m;
    fill(f + 1, f + m + 1, 1);
    for (int i = 1; i < n; ++i)
    {
        char c;
        cin >> c;
        for (int j = 1; j <= m; ++j)
            s[j] = (s[j - 1] + f[j]) % mod;
        for (int j = 1; j <= m; ++j)
        {
            int x = s[j - 1], y = (s[m] - s[j] + mod) % mod;
            if (c == '<')
                f[j] = x;
            else if (c == '>')
                f[j] = y;
            else
                f[j] = (x + y) % mod;
        }
    }
    int ans = 0;
    for (int j = 1; j <= m; ++j)
        ans = (ans + f[j]) % mod;
    cout << ans;
}
