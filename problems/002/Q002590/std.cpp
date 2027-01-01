#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, c[N];
char a[N];
void add(int x, int v)
{
    for (int i = x; i <= n; i += i & -i)
        c[i] ^= v;
}
int sum(int x)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s ^= c[i];
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    scanf("%s", a + 1);
    for (int i = 1; i <= n; ++i)
        add(i, 1 << (a[i] - 'a'));
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            char z;
            scanf(" %c", &z);
            add(x, (1 << (a[x] - 'a')) ^ (1 << (z - 'a')));
            a[x] = z;
        }
        else
        {
            scanf("%d", &y);
            printf("%d\n", __builtin_popcount(sum(y) ^ sum(x - 1)) / 2);
        }
    }
}
