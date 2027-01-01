#include <bits/stdc++.h>
using namespace std;
const int N = 50000 + 10;
const int W = (N + 63) / 64;
using ull = unsigned long long;
ull a[26][W], d[W];
string s, t;
int f[N], g[N];

void solve(int res[])
{
    int m = t.size(), w = (m + 63) / 64;
    memset(a, 0, sizeof(a));
    memset(d, 0, sizeof(d));
    for (int i = 0; i < m; ++i)
        a[t[i] - 'a'][i / 64] |= 1ULL << (i % 64);
    for (char c : s)
    {
        ull carry = 1, borrow = 0;
        for (int i = 0; i < w; ++i)
        {
            ull x = d[i] | a[c - 'a'][i], y = (d[i] << 1) | carry;
            carry = d[i] >> 63;
            d[i] = x & ~(x - y - borrow);
            borrow = x < y || (x == y && borrow);
        }
    }
    for (int i = 0; i < m; ++i)
        res[i + 1] = res[i] + ((d[i / 64] >> (i % 64)) & 1);
}

int main()
{
    cin >> s >> t;
    solve(f);
    reverse(s.begin(), s.end());
    reverse(t.begin(), t.end());
    solve(g);
    int m = t.size(), ans = -1, pos = 0, cnt = 0;
    for (int k = 0; k <= m; ++k)
    {
        int v = f[k] + g[m - k];
        if (v > ans)
        {
            ans = v;
            pos = k;
            cnt = 1;
        }
        else if (v == ans)
            ++cnt;
    }
    cout << ans << ' ' << pos << ' ' << cnt << '\n';
}
