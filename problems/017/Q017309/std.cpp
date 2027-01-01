#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 1000000007;
long long f[N], g[N];
int main()
{
    int n, k;
    string s;
    cin >> n >> k >> s;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        fill(g, g + k + 1, 0);
        for (int j = 0; j <= min(i - 1, k); ++j)
        {
            if (s[i - 1] != '1')
                g[j] = (g[j] + (j + 1) * f[j]) % mod;
            if (s[i - 1] != '0' && j < k)
                g[j + 1] = (g[j + 1] + (i - j - 1) * f[j]) % mod;
        }
        copy(g, g + k + 1, f);
    }
    cout << f[k];
}
