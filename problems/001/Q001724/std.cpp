#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int nxt[N], id[N], cnt[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        nxt[i] = i % n + 1;
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        swap(nxt[x], nxt[y]);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (id[i])
            continue;
        int x = i;
        do
        {
            id[x] = i;
            cnt[i]++;
            x = nxt[x];
        } while (x != i);
    }
    for (int i = 1; i <= n; ++i)
        printf("%d %d\n", id[i], cnt[id[i]]);
}
