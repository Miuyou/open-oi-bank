#include <bits/stdc++.h>
using namespace std;
int a[25], n, ans;
void dfs(int l, int k, long long s)
{
    if (!k)
    {
        if (!s)
            ans++;
        return;
    }
    if (1LL * k * a[l] > s || 1LL * k * a[n] < s)
        return;
    for (int i = l; i <= n; ++i)
        dfs(i, k - 1, s - a[i]);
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
