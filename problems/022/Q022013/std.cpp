#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int pre[400010];
int main()
{
    int n, l;
    long long t;
    string s;
    cin >> n >> l >> t >> s;
    for (int i = 0; i < 2 * n; ++i)
        pre[i + 1] = pre[i] + (s[i % n] == '1');
    int g = 0;
    for (int i = 0; i < n; ++i)
        if (pre[i + l] > pre[i])
            ++g;
    int d = gcd(n, g);
    long long v = n - g, c = 1;
    while (t)
    {
        if (t & 1)
            c = c * v % mod;
        v = v * v % mod;
        t >>= 1;
    }
    cout << n / d << " " << g / d << " " << c;
}
