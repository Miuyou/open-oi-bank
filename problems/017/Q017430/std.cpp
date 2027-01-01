#include <bits/stdc++.h>
using namespace std;
const int N = 5010, mod = 998244353;
long long f[N];
int main()
{
    int n, k;
    string s;
    cin >> n >> k >> s;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = min(i, k); j >= 1; --j)
        {
            long long x = s[i - 1] == '0' ? 0 : f[j - 1];
            if (s[i - 1] != '1')
                x += (i - 1) * f[j];
            f[j] = x % mod;
        }
        f[0] = 0;
    }
    cout << f[k];
}
