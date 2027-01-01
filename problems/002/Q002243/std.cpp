#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int last[N], cnt[N], first[N], a[N], b[N], id[N];
vector<int> edge[N];
tuple<int, int, int> best = {N, 0, 0};
void check(int x, int y)
{
    best = min(best, make_tuple(a[x] + a[y] + b[y], min(x, y), max(x, y)));
}
int main()
{
    int n, m, t = 0;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int k;
        scanf("%d", &k);
        while (k--)
        {
            int x;
            scanf("%d", &x);
            if (last[x] == i)
                continue;
            if (!cnt[x])
                first[x] = i;
            last[x] = i;
            ++cnt[x];
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!cnt[i])
            continue;
        ++t;
        int x = first[i], y = last[i];
        if (cnt[i] == 1)
            ++a[x];
        if (cnt[i] == 2)
        {
            edge[x].push_back(y);
            edge[y].push_back(x);
        }
    }
    iota(id + 1, id + m + 1, 1);
    sort(id + 1, id + m + 1, [](int x, int y)
         {
        if(a[x]!=a[y])return a[x]<a[y];
        return x<y; });
    for (int i = 1; i <= m; ++i)
    {
        for (int j : edge[i])
            ++b[j];
        for (int j = 1; j <= m; ++j)
        {
            int x = id[j];
            if (x != i && !b[x])
            {
                check(i, x);
                break;
            }
        }
        for (int j : edge[i])
            check(i, j);
        for (int j : edge[i])
            b[j] = 0;
    }
    auto [loss, x, y] = best;
    cout << t - loss << " " << x << " " << y << "\n";
}
