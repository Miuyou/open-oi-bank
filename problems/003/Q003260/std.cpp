#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
ull a[1005], delta[65];
int pos[65];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s >> a[i];
        for (int j = 1; j <= m; ++j)
            if (s[j - 1] == '1')
                a[i] |= 1ULL << j;
    }
    int r = 0;
    for (int j = 1; j <= m; ++j)
    {
        int p = r + 1;
        while (p <= n && !(a[p] >> j & 1))
            ++p;
        if (p > n)
            continue;
        swap(a[++r], a[p]);
        pos[j] = r;
        for (int i = 1; i <= n; ++i)
            if (i != r && (a[i] >> j & 1))
                a[i] ^= a[r];
    }
    for (int i = r + 1; i <= n; ++i)
    {
        if (a[i] & 1)
        {
            cout << -1;
            return 0;
        }
    }
    ull x = 0;
    int f = 0;
    for (int i = 1; i <= m; ++i)
    {
        if (pos[i])
        {
            if (a[pos[i]] & 1)
                x |= 1ULL << i;
        }
        else
        {
            delta[f] = 1ULL << i;
            for (int j = 1; j <= m; ++j)
                if (pos[j] && (a[pos[j]] >> i & 1))
                    delta[f] |= 1ULL << j;
            ++f;
        }
    }
    int ans = __builtin_popcountll(x);
    for (int i = 1; i < (1 << f); ++i)
    {
        x ^= delta[__builtin_ctz(i)];
        ans = min(ans, __builtin_popcountll(x));
    }
    cout << ans;
}
