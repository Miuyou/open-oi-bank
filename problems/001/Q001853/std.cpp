#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int c[N], p = 1;
long long a[N], ans[3];
void dfs(long long n)
{
    if (a[p] >= n)
    {
        ans[c[p]] += 2 * n - 1;
        a[p] -= n;
        if (!a[p])
            p++;
        return;
    }
    dfs(n / 2);
    dfs(n / 2);
    ans[2]++;
}
int main()
{
    int h, r;
    cin >> h >> r;
    for (int i = 1; i <= r; ++i)
        cin >> c[i] >> a[i];
    dfs(1LL << h);
    cout << ans[0] << " " << ans[1] << " " << ans[2];
}
