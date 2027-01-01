#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int f[N], sz[N], cnt;
int find(int x)
{
    if (f[x] == x)
        return x;
    cnt++;
    return f[x] = find(f[x]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        sz[i] = 1;
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        cnt = 0;
        x = find(x);
        if (op == 1)
        {
            scanf("%d", &y);
            y = find(y);
            if (x != y)
            {
                if (sz[x] < sz[y] || (sz[x] == sz[y] && x > y))
                    swap(x, y);
                f[y] = x;
                sz[x] += sz[y];
            }
        }
        printf("%d %d\n", x, cnt);
    }
}
