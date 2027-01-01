#include <bits/stdc++.h>
using namespace std;
const int M = 2010, mod = 998244353;
int p[M], f[M], s[M];
int main()
{
    int n, m;
    cin >> n >> m;
    string a, b;
    for (int i = 1; i <= n; ++i)
    {
        cin >> b;
        for (int j = 1; j <= m; ++j)
        {
            if (i == 1 && j == 1)
            {
                p[j] = f[j] = s[j] = 1;
                continue;
            }
            p[j] = (p[j] + p[j - 1]) % mod;
            int t = p[j];
            if (i > 1 && a[j - 1] == b[j - 1])
                t = (t + f[j]) % mod;
            if (j > 1 && b[j - 2] == b[j - 1])
                t = (t + f[j - 1]) % mod;
            f[j] = t;
            s[j] = ((s[j] + s[j - 1]) % mod + f[j]) % mod;
        }
        a.swap(b);
    }
    cout << s[m];
}
