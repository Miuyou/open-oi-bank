#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 20;
int cost[N], cnt[N];
void add(int s, int c, int t)
{
    if (!t)
        return;
    if (!cnt[s] || c < cost[s])
        cost[s] = c, cnt[s] = t;
    else if (c == cost[s])
        cnt[s] += t;
}
int main()
{
    int n, w, q;
    cin >> n >> w >> q;
    for (int i = 1; i <= n; ++i)
    {
        int a, c;
        scanf("%d%d", &a, &c);
        add(a, c, 1);
    }
    for (int i = 0; i < w; ++i)
        for (int s = 0; s < (1 << w); ++s)
            if (s & (1 << i))
            {
                int t = s ^ (1 << i);
                add(s, cost[t], cnt[t]);
            }
    while (q--)
    {
        int x;
        scanf("%d", &x);
        int t = x ^ ((1 << w) - 1);
        printf("%d %d\n", cnt[t] ? cost[t] : -1, cnt[t]);
    }
}
