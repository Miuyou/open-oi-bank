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
int l[N], r[N];
int main()
{
    string s;
    int g;
    cin >> s >> g;
    fill(l, l + N, N);
    for (int i = 0; i < (int)s.size(); ++i)
    {
        extend(s[i] - 'a');
        l[last] = r[last] = i;
    }
    order();
    long long ans = 0;
    for (int i = tot; i >= 2; --i)
    {
        int x = id[i], p = fa[x];
        l[p] = min(l[p], l[x]);
        r[p] = max(r[p], r[x]);
        ans += max(0, min(len[x], r[x] - l[x] - g) - len[p]);
    }
    cout << ans;
}
