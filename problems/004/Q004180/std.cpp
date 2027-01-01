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
int bucket[N], id[N];
void order()
{
    for (int i = 1; i <= tot; ++i)
        bucket[len[i]]++;
    for (int i = 1; i <= tot; ++i)
        bucket[i] += bucket[i - 1];
    for (int i = 1; i <= tot; ++i)
        id[bucket[len[i]]--] = i;
}
string s[21];
int mask[N];
long long ans[1 << 20];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
    {
        cin >> s[i];
        int x = 1;
        for (char c : s[i])
            x = extend(x, c - 'a');
    }
    for (int i = 0; i < n; ++i)
    {
        int x = 1;
        for (char c : s[i])
        {
            x = tr[x][c - 'a'];
            mask[x] |= 1 << i;
        }
    }
    order();
    for (int i = tot; i >= 2; --i)
    {
        int x = id[i];
        mask[fa[x]] |= mask[x];
        ans[mask[x]] += len[x] - len[fa[x]];
    }
    while (q--)
    {
        string p;
        cin >> p;
        int k = 0;
        for (int i = 0; i < n; ++i)
            if (p[i] == '1')
                k |= 1 << i;
        printf("%lld\n", ans[k]);
    }
}
