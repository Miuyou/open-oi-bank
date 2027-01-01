#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int n, a[N], bit[10][N];
void add(int c, int x, int d)
{
    for (int i = x; i <= n; i += i & -i)
        bit[c][i] += d;
}
int sum(int c, int x)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s += bit[c][i];
    return s;
}
int main()
{
    int q, last = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        add(a[i], i, 1);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        x ^= last;
        y ^= last;
        if (op == 1)
        {
            add(a[x], x, -1);
            a[x] = y;
            add(a[x], x, 1);
            continue;
        }
        int d, k, now = 0;
        scanf("%d%d", &d, &k);
        d ^= last;
        k ^= last;
        for (int i = 0; i < 10; ++i)
        {
            int c = (d + i) % 10;
            int t = sum(c, y) - sum(c, x - 1);
            if (now + t >= k)
            {
                last = c;
                printf("%d %d\n", last, now + 1);
                break;
            }
            now += t;
        }
    }
}
