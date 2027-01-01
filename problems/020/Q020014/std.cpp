#include <bits/stdc++.h>
using namespace std;
const int M = 110, K = 128, inf = 1000000;
int a[M], f[M][K];
int check(int n, int k, const string &s)
{
    int on = 0, off = 0, cnt = 0, w[8] = {};
    for (int i = 0; i < n; ++i)
    {
        if (s[i] == '1')
        {
            on |= 1 << i;
            ++cnt;
        }
        if (s[i] == '0')
            off |= 1 << i;
    }
    for (int t = 0; t < (1 << n); ++t)
    {
        if (t & off)
            continue;
        if (t & (t << 1))
            continue;
        int b = 0;
        for (int i = 0; i < n; ++i)
            b += t >> i & 1;
        bool ok = (t & on) == on;
        if (ok && b == k)
            ++w[1];
        if ((t & 1) && (t >> (n - 1) & 1))
            continue;
        if (b == k)
            ++w[3];
        if (!ok)
            continue;
        if (b == k)
            ++w[0];
        if (b <= k)
            ++w[2];
        if (t == on && b == k)
            ++w[4];
        if (b == k + cnt)
            ++w[5];
    }
    w[6] = w[0] ? w[0] : -1;
    w[7] = w[0] > 0;
    int mask = 0;
    for (int j = 1; j <= 7; ++j)
        if (w[j] != w[0])
            mask |= 1 << (j - 1);
    return mask;
}
int main()
{
    int m;
    cin >> m;
    for (int i = 1; i <= m; ++i)
    {
        int n, k;
        string s;
        cin >> n >> k >> s;
        a[i] = check(n, k, s);
    }
    fill(f[m + 1] + 1, f[m + 1] + K, inf);
    for (int i = m; i; --i)
        for (int s = 0; s < K; ++s)
            f[i][s] = min(f[i + 1][s], 1 + f[i + 1][s & ~a[i]]);
    int s = K - 1;
    if (f[1][s] == inf)
    {
        cout << -1;
        return 0;
    }
    cout << f[1][s];
    for (int i = 1; i <= m; ++i)
        if (f[i][s] == 1 + f[i + 1][s & ~a[i]])
        {
            cout << " " << i;
            s &= ~a[i];
        }
}
