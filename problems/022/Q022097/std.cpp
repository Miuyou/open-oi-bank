#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, r, son[N][2], p[N], pos[N], tot, ans;
bool ok = true;
void dfs(int x, int t)
{
    if (!x)
        return;
    int l = son[x][0], b = son[x][1];
    if (l || b)
    {
        int w = l ? pos[l] > pos[x] : pos[b] < pos[x];
        if (w != t)
            ++ans;
        t = w;
    }
    dfs(son[x][t], t);
    if (p[++tot] != x)
        ok = false;
    dfs(son[x][t ^ 1], t);
}
int main()
{
    cin >> n >> r;
    for (int i = 1; i <= n; ++i)
        cin >> son[i][0] >> son[i][1];
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        pos[p[i]] = i;
    }
    dfs(r, 0);
    cout << (ok ? ans : -1);
}
