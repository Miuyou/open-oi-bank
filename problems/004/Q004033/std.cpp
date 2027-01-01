#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int fa[N], last[N], son[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
        scanf("%d", &fa[i]);
    for (int i = 1; i <= q; ++i)
    {
        int x;
        scanf("%d", &x);
        last[x] = i;
    }
    for (int i = n; i >= 2; --i)
    {
        int p = fa[i];
        if (last[i] > last[p])
        {
            last[p] = last[i];
            son[p] = i;
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", son[i], i == n ? '\n' : ' ');
}
