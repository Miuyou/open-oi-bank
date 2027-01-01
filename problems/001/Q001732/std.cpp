#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int l[N], r[N];
void link(int x, int y)
{
    r[x] = y;
    l[y] = x;
}
int main()
{
    int n, q, rev = 0;
    cin >> n >> q;
    for (int i = 0; i <= n; ++i)
        link(i, i + 1);
    while (q--)
    {
        int op, x, y;
        scanf("%d", &op);
        if (op == 2)
        {
            rev ^= 1;
            continue;
        }
        scanf("%d", &x);
        if (op == 1)
        {
            scanf("%d", &y);
            link(l[x], r[x]);
            int a = rev ? y : l[y], b = rev ? r[y] : y;
            link(a, x);
            link(x, b);
        }
        else
        {
            int a = l[x], b = r[x];
            if (b == n + 1)
                b = 0;
            if (rev)
                swap(a, b);
            printf("%d %d\n", a, b);
        }
    }
}
