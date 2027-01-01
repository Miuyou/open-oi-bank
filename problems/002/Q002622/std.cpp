#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, w[N], a[N], pos[N];
bool better(int x, int y)
{
    if (w[a[x]] != w[a[y]])
        return w[a[x]] < w[a[y]];
    return a[x] < a[y];
}
void move(int x, int y)
{
    swap(a[x], a[y]);
    pos[a[x]] = x;
    pos[a[y]] = y;
}
void down(int p)
{
    while (p * 2 <= n)
    {
        int j = p * 2;
        if (j < n && better(j + 1, j))
            j++;
        if (!better(j, p))
            break;
        move(p, j);
        p = j;
    }
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &w[i]);
        a[i] = pos[i] = i;
    }
    for (int i = n / 2; i; --i)
        down(i);
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        int p = pos[x];
        if (op == 2)
        {
            printf("%d\n", p);
            continue;
        }
        if (!p)
            continue;
        move(p, n);
        n--;
        pos[x] = 0;
        if (p > n)
            continue;
        if (p > 1 && better(p, p / 2))
        {
            while (p > 1 && better(p, p / 2))
            {
                move(p, p / 2);
                p /= 2;
            }
        }
        else
            down(p);
    }
}
