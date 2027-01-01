#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int f[N], sum[26];
int main()
{
    int n, k;
    string s;
    cin >> n >> k >> s;
    s = " " + s;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (i >= 3)
        {
            int c = s[i - 2] - 'a';
            sum[c] = (sum[c] + f[i - 2]) % mod;
        }
        int j = i - k - 1;
        if (j >= 1)
        {
            int c = s[j] - 'a';
            sum[c] = (sum[c] - f[j] + mod) % mod;
        }
        f[i] = (f[i - 1] + sum[s[i] - 'a']) % mod;
    }
    cout << f[n];
}
