#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int root[20], who[N], pos[N];
long long key[N];
vector<int> son[N];
bool before(int x, int y)
{
    if (key[x] != key[y])
        return key[x] < key[y];
    return x < y;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &key[i]);
        who[i] = pos[i] = i;
        int u = i, k = 0;
        while (root[k])
        {
            int v = root[k];
            root[k] = 0;
            if (before(v, u))
                swap(u, v);
            son[u].push_back(v);
            ++k;
        }
        root[k] = u;
    }
    while (q--)
    {
        int x, d;
        scanf("%d%d", &x, &d);
        key[x] += d;
        int cnt = 0, moves = 0;
        while (!son[pos[x]].empty())
        {
            int u = pos[x], v = son[u][0];
            cnt += son[u].size();
            for (int i = 1; i < (int)son[u].size(); ++i)
            {
                int t = son[u][i];
                if (before(who[t], who[v]))
                    v = t;
            }
            int y = who[v];
            if (!before(y, x))
                break;
            swap(who[u], who[v]);
            swap(pos[x], pos[y]);
            ++moves;
        }
        printf("%d %d\n", cnt, moves);
    }
}
