#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int pre[N], pos[N], b[N];
long long ans = 1;
void solve(int p, int q, int s)
{
    int x = pre[p];
    if (s == 1)
    {
        if (b[x] == 1)
            ans = 0;
        return;
    }
    int t = pos[pre[p + 1]] - q + 1;
    if (t == s - 1)
    {
        if (b[x] == -1)
            ans = ans * 2 % mod;
    }
    else
    {
        if (b[x] == 0)
            ans = 0;
        solve(p + 1 + t, q + t, s - 1 - t);
    }
    solve(p + 1, q, t);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> pre[i];
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        pos[x] = i;
    }
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    solve(1, 1, n);
    cout << ans;
}
