#include <bits/stdc++.h>
using namespace std;
int n, a[30], ans;
void dfs(int i, int k, long long s)
{
    if (!k)
    {
        if (!s)
            ans++;
        return;
    }
    if (n - i + 1 < k || s <= 0)
        return;
    dfs(i + 1, k, s);
    dfs(i + 1, k - 1, s - a[i]);
}
int main()
{
    int k;
    long long s;
    cin >> n >> k >> s;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    dfs(1, k, s);
    cout << ans;
}
