#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, a[N], ans;

void dfs(int p)
{
    if (a[(n + 1) / 2] >= a[p] && (p == 1 || a[p / 2] > a[p]))
        ++ans;
    if (p * 2 <= n)
        dfs(p * 2);
    if (p * 2 + 1 <= n && a[p] > a[p * 2])
        dfs(p * 2 + 1);
}

int main()
{
    int h;
    cin >> n >> h;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    dfs(1);
    cout << ans << '\n';
}
