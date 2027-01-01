#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int P = 1000000007;
int a[N], b[N], ans, ways = 1;
bool ok = true;
long long leftSize(long long n)
{
    if (n <= 1)
        return 0;
    long long p = 1LL << (62 - __builtin_clzll(n));
    return p - 1 + min(p, n - (2 * p - 1));
}
int dfs(int x)
{
    if (!x)
        return 0;
    int l = dfs(a[x]), r = dfs(b[x]);
    if (l + r == 0)
        return 1;
    int k = leftSize(l + r + 1);
    if (l == k && r == k)
        ways = ways * 2 % P;
    else if (l != k)
    {
        if (r == k)
            ++ans;
        else
            ok = false;
    }
    return l + r + 1;
}
int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i], &b[i]);
    dfs(s);
    if (ok)
        cout << ans << " " << ways;
    else
        cout << "NO";
}
