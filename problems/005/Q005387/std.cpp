#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int rt, l[N], r[N];
void read()
{
    cin >> n >> rt;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
}

int d[N], s[N], h[N];
void dfs(int x, int b, int t)
{
    if (!x)
        return;
    s[x] = b;
    d[x] = t;
    dfs(l[x], r[x], t + 1);
    dfs(r[x], l[x], t + 1);
    h[x] = max(h[l[x]], h[r[x]]) + 1;
}
int main()
{
    read();
    h[0] = -1;
    dfs(rt, 0, 0);
    for (int i = 1; i <= n; ++i)
        printf("%d %d %d\n", s[i], d[i], h[i]);
}
