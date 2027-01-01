#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
char s[3505], t[3505];
long long f[3505];
int main()
{
    cin >> (s + 1) >> (t + 1);
    int n = strlen(s + 1), m = strlen(t + 1);
    for (int i = 1; i <= n; ++i)
    {
        long long pre = 0;
        for (int j = 1; j <= m; ++j)
        {
            long long x = f[j];
            f[j] = f[j] + f[j - 1] - pre;
            if (s[i] == t[j])
                f[j] += 1 + pre;
            f[j] = (f[j] + mod) % mod;
            pre = x;
        }
    }
    cout << f[m];
}
