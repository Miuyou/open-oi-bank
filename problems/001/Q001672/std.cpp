#include <bits/stdc++.h>
using namespace std;
int n, m, ans;
bool used[12];
string a[12];
void dfs(int i, int k)
{
    if (!k)
    {
        ans++;
        return;
    }
    if (n - i < k)
        return;
    dfs(i + 1, k);
    for (int j = 0; j < m; ++j)
    {
        if (used[j] || a[i][j] == '#')
            continue;
        used[j] = true;
        dfs(i + 1, k - 1);
        used[j] = false;
    }
}
int main()
{
    int k;
    cin >> n >> m >> k;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    dfs(0, k);
    cout << ans;
}
