#include <bits/stdc++.h>
using namespace std;
int p[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
int n, k;
long long ans, b;
void dfs(int i, int m, int t, long long x)
{
    if (i == k)
    {
        if (t == 1)
            ans = min(ans, x);
        return;
    }
    if (m < k - i || t == 1)
        return;
    for (int j = 1; j <= m; ++j)
    {
        if (x > (ans - 1) / p[i])
            break;
        x *= p[i];
        if (t % (j + 1) == 0)
            dfs(i + 1, j - 1, t / (j + 1), x);
    }
}
int main()
{
    cin >> n >> k >> b;
    ans = b + 1;
    dfs(0, 60, n, 1);
    cout << (ans > b ? -1 : ans);
}
