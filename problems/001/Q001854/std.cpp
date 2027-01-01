#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int pos[N], post[N];
long long w[N], f[N];
int solve(int l, int r, int k)
{
    if (l > r)
        return 0;
    int x = post[k], m = pos[x];
    int a = solve(l, m - 1, k - (r - m) - 1);
    int b = solve(m + 1, r, k - 1);
    long long left = max(f[a], w[a] + f[b]);
    long long right = max(f[b], w[b] + f[a]);
    f[x] = max(w[a] + w[b] + w[x], min(left, right));
    return x;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &w[i]);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        pos[x] = i;
    }
    for (int i = 1; i <= n; ++i)
        scanf("%d", &post[i]);
    int root = solve(1, n, n);
    cout << f[root];
}
