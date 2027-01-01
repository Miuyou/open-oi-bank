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
int main()
{
    string s;
    int l, r;
    cin >> s >> l >> r;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        extend(s[i] - 'a');
        int a = max(len[fa[last]] + 1, l), b = min(r, len[last]);
        if (i)
            printf(" ");
        printf("%d", max(0, b - a + 1));
    }
}
