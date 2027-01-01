#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long f[4005], g[4005];
char s[4005];
int main()
{
    int n, h;
    cin >> n >> h >> s;
    f[0] = 1;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j <= h; ++j)
            g[j] = 0;
        for (int j = 0; j <= h; ++j)
        {
            if (s[i] != 'R' && j < h)
                g[j + 1] = (g[j + 1] + f[j]) % mod;
            if (s[i] != 'L' && j)
                g[j - 1] = (g[j - 1] + j * f[j]) % mod;
        }
        for (int j = 0; j <= h; ++j)
            f[j] = g[j];
    }
    cout << f[0];
}
