#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int c[1 << 20], pw[200010];
int main()
{
    int n, w;
    cin >> n >> w;
    pw[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++c[x];
        pw[i] = pw[i - 1] * 2 % mod;
    }
    for (int i = 0; i < w; ++i)
        for (int s = 0; s < (1 << w); ++s)
            if (!(s & (1 << i)))
                c[s] += c[s | (1 << i)];
    long long ans = 0;
    for (int s = 0; s < (1 << w); ++s)
    {
        if (__builtin_popcount(s) & 1)
            ans -= pw[c[s]] - 1;
        else
            ans += pw[c[s]] - 1;
    }
    cout << (ans % mod + mod) % mod;
}
