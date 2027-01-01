#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, sa[N], rk[N], tmp[N], id[N], cnt[N], h[N];
string s;
void build()
{
    n = s.size();
    s = " " + s;
    int m = 127;
    for (int i = 1; i <= n; ++i)
        cnt[rk[i] = s[i]]++;
    for (int i = 1; i <= m; ++i)
        cnt[i] += cnt[i - 1];
    for (int i = n; i; --i)
        sa[cnt[rk[i]]--] = i;
    for (int k = 1; k <= n; k *= 2)
    {
        int p = 0;
        for (int i = n - k + 1; i <= n; ++i)
            id[++p] = i;
        for (int i = 1; i <= n; ++i)
            if (sa[i] > k)
                id[++p] = sa[i] - k;
        fill(cnt, cnt + m + 1, 0);
        for (int i = 1; i <= n; ++i)
            cnt[rk[i]]++;
        for (int i = 1; i <= m; ++i)
            cnt[i] += cnt[i - 1];
        for (int i = n; i; --i)
            sa[cnt[rk[id[i]]]--] = id[i];
        p = 0;
        for (int i = 1; i <= n; ++i)
        {
            int x = sa[i], y = sa[i - 1];
            if (i == 1 || rk[x] != rk[y] || (x + k <= n ? rk[x + k] : 0) != (y + k <= n ? rk[y + k] : 0))
                p++;
            tmp[x] = p;
        }
        copy(tmp + 1, tmp + n + 1, rk + 1);
        m = p;
        if (m == n)
            break;
    }
    for (int i = 1, k = 0; i <= n; ++i)
    {
        if (k)
            k--;
        if (rk[i] == 1)
            continue;
        int j = sa[rk[i] - 1];
        while (i + k <= n && j + k <= n && s[i + k] == s[j + k])
            k++;
        h[rk[i]] = k;
    }
}
int f[19][N], lg[N];
void init()
{
    for (int i = 1; i <= n; ++i)
    {
        f[0][i] = h[i];
        if (i > 1)
            lg[i] = lg[i / 2] + 1;
    }
    for (int j = 1; (1 << j) <= n; ++j)
        for (int i = 1; i + (1 << j) - 1 <= n; ++i)
            f[j][i] = min(f[j - 1][i], f[j - 1][i + (1 << (j - 1))]);
}
int lcp(int x, int y)
{
    if (x == y)
        return n - x + 1;
    int l = rk[x], r = rk[y];
    if (l > r)
        swap(l, r);
    int k = lg[r - l];
    return min(f[k][l + 1], f[k][r - (1 << k) + 1]);
}
int main()
{
    int q;
    cin >> s >> q;
    build();
    init();
    while (q--)
    {
        int x, y, l, r;
        scanf("%d%d%d%d", &x, &y, &l, &r);
        int a = y - x + 1, b = r - l + 1, k = min({a, b, lcp(x, l)}), ans;
        if (k == min(a, b))
            ans = (a > b) - (a < b);
        else
            ans = s[x + k] < s[l + k] ? -1 : 1;
        printf("%d %d\n", k, ans);
    }
}
