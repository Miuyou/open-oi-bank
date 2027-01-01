#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int K = 19;
int root[K], ch[N][K], key[N];
bool before(int u, int v)
{
    if (!u)
        return false;
    if (!v)
        return true;
    if (key[u] != key[v])
        return key[u] < key[v];
    return u < v;
}
void put(int u, int k)
{
    while (root[k])
    {
        int v = root[k];
        root[k] = 0;
        if (before(v, u))
            swap(u, v);
        ch[u][k] = v;
        ++k;
    }
    root[k] = u;
}
int bestRank()
{
    int k = -1;
    for (int i = 0; i < K; ++i)
    {
        if (root[i] && (k < 0 || before(root[i], root[k])))
            k = i;
    }
    return k;
}
void popMin()
{
    int k = bestRank();
    if (k < 0)
        return;
    int u = root[k];
    root[k] = 0;
    for (int i = 0; i < k; ++i)
        put(ch[u][i], i);
}
int secondId()
{
    int k = bestRank();
    if (k < 0)
        return 0;
    int ans = 0;
    for (int i = 0; i < K; ++i)
    {
        if (i != k && before(root[i], ans))
            ans = root[i];
    }
    for (int i = 0; i < k; ++i)
    {
        int v = ch[root[k]][i];
        if (before(v, ans))
            ans = v;
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int op;
        scanf("%d", &op);
        if (op == 1)
        {
            scanf("%d", &key[i]);
            put(i, 0);
        }
        else if (op == 2)
            popMin();
        else
            printf("%d\n", secondId());
    }
}
