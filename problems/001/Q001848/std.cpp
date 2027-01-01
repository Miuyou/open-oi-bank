#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
char s[N];
int l[N], r[N], ans[N], cnt;
void dfs(int x)
{
    if (!x)
        return;
    if (s[x] == 'A')
        ans[++cnt] = x;
    dfs(l[x]);
    if (s[x] == 'B')
        ans[++cnt] = x;
    dfs(r[x]);
    if (s[x] == 'C')
        ans[++cnt] = x;
}
int main()
{
    int n;
    cin >> n >> (s + 1);
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    dfs(1);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
