#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
string a[N];
bool vis[N];
int n, cnt, sum;
void dfs(int x)
{
    vis[x] = true;
    cnt++;
    for (int i = 0; i < n; ++i)
    {
        if (a[x][i] == '0')
            continue;
        sum++;
        if (!vis[i])
            dfs(i);
    }
}
int main()
{
    cin >> n;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
        if (a[i][i] == '0')
        {
            cout << 1;
            return 0;
        }
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < i; ++j)
            if (a[i][j] != a[j][i])
            {
                cout << 2;
                return 0;
            }
    int k = 0, ans = 0;
    for (int i = 0; i < n; ++i)
    {
        if (vis[i])
            continue;
        cnt = sum = 0;
        dfs(i);
        if (sum != cnt * cnt)
        {
            cout << 3;
            return 0;
        }
        k++;
        ans = max(ans, cnt);
    }
    cout << k << " " << ans;
}
