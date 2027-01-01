#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, p[N], a[N];
void dfs(int l, int r, int k)
{
    if (l > r)
        return;
    int x = a[k], mid = p[x];
    dfs(l, mid - 1, k + 1);
    dfs(mid + 1, r, k + mid - l + 1);
    printf("%d %d\n", x, r - l + 1);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        p[x] = i;
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    dfs(1, n, 1);
}
