#include <bits/stdc++.h>
using namespace std;
int n, ans;
string a[15];
bool col[15], p[30], q[30];
void dfs(int i)
{
    if (i == n)
    {
        ans++;
        return;
    }
    for (int j = 0; j < n; ++j)
    {
        if (a[i][j] == '#' || col[j] || p[i + j] || q[i - j + n])
            continue;
        col[j] = p[i + j] = q[i - j + n] = true;
        dfs(i + 1);
        col[j] = p[i + j] = q[i - j + n] = false;
    }
}
int main()
{
    cin >> n;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    dfs(0);
    cout << ans;
}
