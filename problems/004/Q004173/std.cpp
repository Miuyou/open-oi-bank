#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
int tr[N][26], fa[N], len[N], tot = 1, last = 1;
void extend(int c)
{
    int p = last, x = ++tot;
    last = x;
    len[x] = len[p] + 1;
    while (p && !tr[p][c])
    {
        tr[p][c] = x;
        p = fa[p];
    }
    if (!p)
        fa[x] = 1;
    else
    {
        int q = tr[p][c];
        if (len[q] == len[p] + 1)
            fa[x] = q;
        else
        {
            int y = ++tot;
            len[y] = len[p] + 1;
            fa[y] = fa[q];
            memcpy(tr[y], tr[q], sizeof(tr[q]));
            while (p && tr[p][c] == q)
            {
                tr[p][c] = y;
                p = fa[p];
            }
            fa[x] = fa[q] = y;
        }
    }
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
int cnt[N];
long long num[N], sum[N];
int main()
{
    string s;
    int q;
    cin >> s >> q;
    for (char c : s)
    {
        extend(c - 'a');
        cnt[last] = 1;
    }
    order();
    for (int i = tot; i >= 2; --i)
    {
        int x = id[i], p = fa[x], k = cnt[x];
        cnt[p] += k;
        int l = len[p] + 1, r = len[x];
        num[k] += r - l + 1;
        sum[k] += 1LL * (l + r) * (r - l + 1) / 2;
    }
    while (q--)
    {
        int k;
        scanf("%d", &k);
        printf("%lld %lld\n", num[k], sum[k]);
    }
}
