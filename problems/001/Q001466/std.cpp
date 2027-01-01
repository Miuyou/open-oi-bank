#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int cnt[N], sum[N], k, ans;
void dfs(int x)
{
    if (cnt[x])
        return;
    cnt[x] = 1;
    sum[x] = x == k;
    ans++;
    if (x == 1)
        return;
    int a = x / 2, b = x - a;
    dfs(a);
    dfs(b);
    cnt[x] += cnt[a] + cnt[b];
    sum[x] += sum[a] + sum[b];
}
int main()
{
    int n;
    cin >> n >> k;
    dfs(n);
    cout << cnt[n] << " " << ans << " " << sum[n];
}
