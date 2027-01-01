#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
int tr[N][26], fa[N], len[N], tot = 1;
int split(int p, int c)
{
    int q = tr[p][c];
    if (len[q] == len[p] + 1)
        return q;
    int y = ++tot;
    len[y] = len[p] + 1;
    fa[y] = fa[q];
    memcpy(tr[y], tr[q], sizeof(tr[q]));
    while (p && tr[p][c] == q)
    {
        tr[p][c] = y;
        p = fa[p];
    }
    fa[q] = y;
    return y;
}
int extend(int p, int c)
{
    if (tr[p][c])
        return split(p, c);
    int x = ++tot;
    len[x] = len[p] + 1;
    while (p && !tr[p][c])
    {
        tr[p][c] = x;
        p = fa[p];
    }
    fa[x] = p ? split(p, c) : 1;
    return x;
}
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        int x = 1;
        for (char c : s)
            x = extend(x, c - 'a');
    }
    long long ans = 0, sum = 0;
    for (int i = 2; i <= tot; ++i)
    {
        int l = len[fa[i]] + 1, r = len[i];
        ans += r - l + 1;
        sum += 1LL * (l + r) * (r - l + 1) / 2;
    }
    cout << ans << " " << sum;
}
