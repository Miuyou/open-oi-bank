#include <bits/stdc++.h>
using namespace std;
const int N = 150000 + 10;
int id[2][N], sz[2][N], last[2][N], nxt[2][N];
map<pair<int, int>, int> cnt;
long long ans;
void merge(int t, int x, int y)
{
    x = id[t][x];
    y = id[t][y];
    if (x == y)
        return;
    if (sz[t][x] < sz[t][y])
        swap(x, y);
    for (int i = y; i; i = nxt[t][i])
    {
        auto it = cnt.find({id[0][i], id[1][i]});
        it->second--;
        ans -= it->second;
        if (!it->second)
            cnt.erase(it);
        id[t][i] = x;
        ans += cnt[{id[0][i], id[1][i]}]++;
    }
    nxt[t][last[t][x]] = y;
    last[t][x] = last[t][y];
    sz[t][x] += sz[t][y];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        for (int t = 0; t < 2; ++t)
        {
            id[t][i] = last[t][i] = i;
            sz[t][i] = 1;
        }
        cnt[{i, i}] = 1;
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        merge(op - 1, x, y);
        printf("%lld\n", ans);
    }
}
