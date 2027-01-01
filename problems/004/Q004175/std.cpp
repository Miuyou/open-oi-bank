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
int best[N], f[N];
int main()
{
    int k;
    string s;
    cin >> k >> s;
    for (char c : s)
        extend(c - 'a');
    order();
    copy(len + 1, len + tot + 1, best + 1);
    for (int i = 2; i <= k; ++i)
    {
        cin >> s;
        fill(f + 1, f + tot + 1, 0);
        int x = 1, t = 0;
        for (char c : s)
        {
            int w = c - 'a';
            while (x != 1 && !tr[x][w])
            {
                x = fa[x];
                t = len[x];
            }
            if (tr[x][w])
            {
                x = tr[x][w];
                t++;
            }
            f[x] = max(f[x], t);
        }
        for (int j = tot; j >= 2; --j)
        {
            int y = id[j], p = fa[y];
            f[p] = max(f[p], min(len[p], f[y]));
            best[y] = min(best[y], f[y]);
        }
    }
    cout << *max_element(best + 1, best + tot + 1);
}
