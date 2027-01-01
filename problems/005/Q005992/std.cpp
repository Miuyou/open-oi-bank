#include <bits/stdc++.h>
using namespace std;
int f[500010], cnt[500010];
int main()
{
    string s;
    int m;
    cin >> s >> m;
    int n = s.size(), q = m, k = 1;
    for (int p : {2, 5})
    {
        int e = 0;
        while (q % p == 0)
        {
            q /= p;
            ++e;
        }
        k = max(k, e);
    }
    int d = m / q;
    long long w = 1, ans = 0;
    for (int i = n - 1; i >= 0; --i)
    {
        f[i] = (f[i + 1] + w * (s[i] - '0')) % q;
        w = w * 10 % q;
    }
    int v = 0;
    for (int i = 1; i <= n; ++i)
    {
        v = (v * 10 + s[i - 1] - '0') % d;
        if (i >= k)
        {
            ++cnt[f[i - k]];
            if (!v)
                ans += cnt[f[i]];
        }
        long long x = 0, t = 1;
        for (int j = 1; j < k && j <= i; ++j)
        {
            x = (x + (s[i - j] - '0') * t) % m;
            ans += x == 0;
            t = t * 10 % m;
        }
    }
    cout << ans;
}
