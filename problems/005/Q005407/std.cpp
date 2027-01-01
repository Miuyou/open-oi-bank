#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int rt, l[N], r[N];
int w[N];
void read()
{
    cin >> n >> rt;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
}

int pre, ans;
void dfs(int x)
{
    if (!x)
        return;
    dfs(l[x]);
    if (pre && w[x] <= w[pre] && !ans)
        ans = x;
    pre = x;
    dfs(r[x]);
}
int main()
{
    read();
    dfs(rt);
    cout << ans;
}
