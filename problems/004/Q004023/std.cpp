#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int MOD = 1000000007;
int fa[N], a[N], sz[N], mark[N], cnt[N];
bool ok[N];
vector<int> son[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &fa[i], &a[i]);
        if (fa[i])
            son[fa[i]].push_back(i);
    }
    int keep = 0;
    for (int i = n; i; --i)
    {
        int d = son[i].size();
        sz[i] = 1;
        ok[i] = true;
        for (int v : son[i])
        {
            sz[i] += sz[v];
            int k = son[v].size();
            if (!ok[v] || a[i] > a[v] || k >= d || mark[k] == i)
                ok[i] = false;
            mark[k] = i;
        }
        if (!fa[i] && ok[i])
        {
            if (!cnt[d])
                keep += sz[i];
            ++cnt[d];
        }
    }
    long long ways = 1;
    for (int i = 0; i < n; ++i)
        if (cnt[i])
            ways = ways * cnt[i] % MOD;
    cout << n - keep << " " << ways << "\n";
}
