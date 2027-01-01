#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int n, m, a[N], b[N], cnt[N], pos, root, ans;
void dfs(int x, int d)
{
    if (x > m)
        return;
    dfs(x * 2, d + 1);
    pos++;
    if (x == 1)
        root = b[pos];
    ans += cnt[pos] * d;
    dfs(x * 2 + 1, d + 1);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        if (!m || b[m] != a[i])
            b[++m] = a[i];
        cnt[m]++;
    }
    dfs(1, 1);
    cout << root << " " << ans;
}
