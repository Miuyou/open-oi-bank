#include <bits/stdc++.h>
using namespace std;
bool ok[25][25];
string s;
int n, ans;
void dfs(int l, int k)
{
    if (k == 0)
    {
        if (l == n)
            ans++;
        return;
    }
    for (int i = l; i <= n - k; ++i)
        if (ok[l][i])
            dfs(i + 1, k - 1);
}
int main()
{
    int k;
    cin >> s >> k;
    n = s.size();
    for (int i = n - 1; i >= 0; --i)
        for (int j = i; j < n; ++j)
            ok[i][j] = s[i] == s[j] && (j - i < 2 || ok[i + 1][j - 1]);
    dfs(0, k);
    cout << ans;
}
