#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, a[N], tr[N * 31][2], tot;
void insert(int x, int k)
{
    int p = 0;
    for (int i = k; i >= 0; --i)
    {
        int c = x >> i & 1;
        if (!tr[p][c])
        {
            tr[p][c] = ++tot;
            tr[tot][0] = tr[tot][1] = 0;
        }
        p = tr[p][c];
    }
}
int query(int x, int k)
{
    int p = 0, ans = 0;
    for (int i = k; i >= 0; --i)
    {
        int c = x >> i & 1;
        if (!tr[p][c])
        {
            ans += 1 << i;
            c ^= 1;
        }
        p = tr[p][c];
    }
    return ans;
}
long long solve(int l, int r, int k)
{
    if (k < 0 || l == r)
        return 0;
    int p = l;
    while (p <= r && !(a[p] >> k & 1))
        ++p;
    if (p == l || p > r)
        return solve(l, r, k - 1);
    tot = 0;
    tr[0][0] = tr[0][1] = 0;
    for (int i = l; i < p; ++i)
        insert(a[i], k - 1);
    int ans = INT_MAX;
    for (int i = p; i <= r; ++i)
        ans = min(ans, query(a[i], k - 1));
    return solve(l, p - 1, k - 1) + solve(p, r, k - 1) + ans + (1 << k);
}
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    cout << solve(1, n, 29);
}
