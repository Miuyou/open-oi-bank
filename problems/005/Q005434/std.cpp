#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, r, l[N], b[N], d[N], s[N];
void dfs(int x)
{
    for (int y = l[x]; y; y = b[y])
    {
        d[y] = d[x] + 1;
        dfs(y);
        s[x] += s[y] + 1;
    }
}
int main()
{
    cin >> n >> r;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> b[i];
    dfs(r);
    for (int i = 1; i <= n; ++i)
        printf("%d %d\n", d[i], s[i]);
}
