#include <bits/stdc++.h>
using namespace std;
int n, a[30], ans;
void dfs(int l, int k, long long s)
{
    if (!k)
    {
        if (!s)
            ans++;
        return;
    }
    for (int i = l; i + k - 1 <= n; ++i)
    {
        if (a[i] > s)
            break;
        if (i > l && a[i] == a[i - 1])
            continue;
        dfs(i + 1, k - 1, s - a[i]);
    }
}
int main()
{
    int k;
    long long s;
    cin >> n >> k >> s;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);
    dfs(1, k, s);
    cout << ans;
}
