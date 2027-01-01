#include <bits/stdc++.h>
using namespace std;
int a[25], b[25], n, w, ans, low;
void dfs(int i, int k)
{
    if (ans == low || k >= ans)
        return;
    if (i > n)
    {
        ans = k;
        return;
    }
    for (int j = 1; j <= k; ++j)
    {
        if (b[j] + a[i] > w)
            continue;
        int t = 1;
        while (t < j && b[t] != b[j])
            t++;
        if (t < j)
            continue;
        b[j] += a[i];
        dfs(i + 1, k);
        b[j] -= a[i];
    }
    b[k + 1] = a[i];
    dfs(i + 1, k + 1);
}
int main()
{
    cin >> n >> w;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        sum += a[i];
    }
    sort(a + 1, a + n + 1, greater<int>());
    low = (sum + w - 1) / w;
    ans = n;
    dfs(1, 0);
    cout << ans;
}
