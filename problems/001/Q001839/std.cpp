#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int ch[N][2], d[N], h[2], id[N];
bool son[N];
void dfs(int x, int k)
{
    id[x] = k;
    h[k] = max(h[k], d[x]);
    for (int y : ch[x])
    {
        if (!y)
            continue;
        d[y] = d[x] + 1;
        dfs(y, k);
    }
}
int main()
{
    int n, H, cnt = 0, ans = 0;
    cin >> n >> H;
    for (int i = 1; i <= n; ++i)
    {
        cin >> ch[i][0] >> ch[i][1];
        for (int y : ch[i])
            if (y)
                son[y] = 1;
    }
    for (int i = 1; i <= n; ++i)
        if (!son[i])
            dfs(i, cnt++);
    for (int i = 1; i <= n; ++i)
    {
        int k = id[i];
        if (h[k] > H || d[i] + 1 + h[1 - k] > H)
            continue;
        for (int y : ch[i])
            if (!y)
                ans++;
    }
    cout << ans;
}
