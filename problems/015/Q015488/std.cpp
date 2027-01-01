#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int c[N], l[N], r[N], tot;
vector<int> son[N], pos[N];
void dfs(int x)
{
    l[x] = ++tot;
    pos[c[x]].push_back(tot);
    for (int y : son[x])
        dfs(y);
    r[x] = tot;
}
int countType(int x, int v)
{
    auto &a = pos[v];
    return upper_bound(a.begin(), a.end(), r[x]) - lower_bound(a.begin(), a.end(), l[x]);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            son[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    dfs(1);
    for (int i = 1; i <= n; ++i)
    {
        int v = c[i], cnt = pos[v].size();
        int best = cnt - countType(i, v);
        for (int y : son[i])
            best = max(best, countType(y, v));
        if (i > 1)
            cout << " ";
        cout << cnt - 1 - best;
    }
}
