#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
int main()
{
    long long n, ans = 0;
    string s;
    cin >> n >> s;
    int d = s.size();
    for (int mask = 0; mask < (1 << d); ++mask)
    {
        int k = 0;
        bool zero = false;
        for (int i = 0; i < d; ++i)
            if (mask >> i & 1)
            {
                ++k;
                if (s[i] == '0')
                    zero = true;
            }
        long long t = (10 - k - !zero) * power(10 - k, n - 1) % mod;
        ans += (k % 2 ? -t : t);
    }
    cout << (ans % mod + mod) % mod << "\n";
}
