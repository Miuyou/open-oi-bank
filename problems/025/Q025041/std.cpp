#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 150;
const int M = 500000 + 10;
const int mod = 1000000007;
int tr[N][27], h[N], fa[N], tot = 1, last = 1;
unsigned long long mask[N], want;
int cnt[N], id[N], a[N], b[N], sum[M];

void extend(int c, unsigned long long bit)
{
    int p = last, x = ++tot;
    h[x] = h[p] + 1;
    mask[x] = bit;
    last = x;
    while (p && !tr[p][c])
    {
        tr[p][c] = x;
        p = fa[p];
    }
    if (!p)
    {
        fa[x] = 1;
        return;
    }
    int q = tr[p][c];
    if (h[q] == h[p] + 1)
    {
        fa[x] = q;
        return;
    }
    int y = ++tot;
    h[y] = h[p] + 1;
    fa[y] = fa[q];
    memcpy(tr[y], tr[q], sizeof tr[q]);
    while (p && tr[p][c] == q)
    {
        tr[p][c] = y;
        p = fa[p];
    }
    fa[x] = fa[q] = y;
}

void build()
{
    for (int i = 1; i <= tot; ++i)
        ++cnt[h[i]];
    for (int i = 1; i <= h[last]; ++i)
        cnt[i] += cnt[i - 1];
    for (int i = 1; i <= tot; ++i)
        id[cnt[h[i]]--] = i;
    for (int i = tot; i > 1; --i)
    {
        int x = id[i];
        mask[fa[x]] |= mask[x];
    }
    for (int i = 2; i <= tot; ++i)
    {
        int x = id[i];
        a[x] = ((mask[x] & want) == want ? h[x] : a[fa[x]]);
        b[x] = ((mask[x] & ~want) ? h[x] : b[fa[x]]);
    }
}

int main()
{
    string s, t;
    cin >> s;
    int n = s.size();
    for (int i = 0; i < n; ++i)
    {
        unsigned long long bit = 1ULL << i;
        if (s[i] == '1')
            want |= bit;
        cin >> t;
        if (i)
            extend(26, 0);
        for (char c : t)
            extend(c - 'a', bit);
    }
    build();
    cin >> t;
    int m = t.size(), x = 1, w = 0, ans = 0;
    sum[0] = 1;
    for (int i = 1; i <= m; ++i)
    {
        int c = t[i - 1] - 'a';
        while (x != 1 && !tr[x][c])
        {
            x = fa[x];
            w = h[x];
        }
        if (tr[x][c])
        {
            x = tr[x][c];
            ++w;
        }
        int u = min(w, a[x]), v = min(w, b[x]);
        ans = 0;
        if (u > v)
        {
            ans = sum[i - v - 1];
            if (i > u)
                ans = (ans + mod - sum[i - u - 1]) % mod;
        }
        sum[i] = (sum[i - 1] + ans) % mod;
    }
    cout << ans;
}
