#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int fa[N][19], dep[N];
string s;
int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    for (int i = 18; i >= 0; --i)
        if (dep[fa[x][i]] >= dep[y])
            x = fa[x][i];
    if (x == y)
        return x;
    for (int i = 18; i >= 0; --i)
        if (fa[x][i] != fa[y][i])
        {
            x = fa[x][i];
            y = fa[y][i];
        }
    return fa[x][0];
}
int main()
{
    int q;
    cin >> s >> q;
    int n = s.size();
    dep[1] = 1;
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && s[i] != s[j])
            j = fa[j][0];
        if (s[i] == s[j])
            j++;
        fa[i + 1][0] = j;
        dep[i + 1] = dep[j] + 1;
        for (int k = 1; k <= 18; ++k)
            fa[i + 1][k] = fa[fa[i + 1][k - 1]][k - 1];
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        printf("%d\n", lca(fa[x][0], fa[y][0]));
    }
}
