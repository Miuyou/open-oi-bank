#include <bits/stdc++.h>
using namespace std;
const int N = 2510, mod = 1000000007;
int pre[N], pos[N], base, f[20010];
vector<int> w;
int solve(int p, int q, int s)
{
    if (s == 1)
        return 1;
    int t = pos[pre[p + 1]] - q + 1;
    int l = solve(p + 1, q, t);
    if (t == s - 1)
    {
        w.push_back(l);
        return l;
    }
    int r = solve(p + 1 + t, q + t, s - 1 - t);
    base += r;
    return l + r;
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> pre[i];
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        pos[x] = i;
    }
    solve(1, 1, n);
    k -= base;
    if (k < 0)
    {
        cout << 0;
        return 0;
    }
    f[0] = 1;
    for (int x : w)
    {
        for (int j = k; j >= x; --j)
            f[j] = (f[j] + f[j - x]) % mod;
    }
    cout << f[k];
}
