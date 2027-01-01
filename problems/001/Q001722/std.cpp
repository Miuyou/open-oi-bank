#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int h[N], t[N], nxt[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        h[i] = t[i] = i;
    while (q--)
    {
        char op;
        int x, y;
        scanf(" %c%d", &op, &x);
        if (op == 'M')
        {
            scanf("%d", &y);
            if (!h[y])
                continue;
            if (h[x])
                nxt[t[x]] = h[y];
            else
                h[x] = h[y];
            t[x] = t[y];
            h[y] = t[y] = 0;
        }
        else
        {
            printf("%d\n", h[x]);
            h[x] = nxt[h[x]];
            if (!h[x])
                t[x] = 0;
        }
    }
}
