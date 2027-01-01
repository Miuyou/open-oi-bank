#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
char s[500005];
long long f[26], g[26];
int main()
{
    cin >> s;
    long long a = 0, b = 1;
    for (int i = 0; s[i]; ++i)
    {
        int c = s[i] - 'a';
        long long x = b, y = a;
        a = (a - f[c] + x + mod) % mod;
        b = (b - g[c] + y + mod) % mod;
        f[c] = x;
        g[c] = y;
    }
    cout << a << " " << (b + mod - 1) % mod;
}
