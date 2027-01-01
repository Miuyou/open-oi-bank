#include <bits/stdc++.h>
using namespace std;
string s;
int n, ans;
void dfs(int p, int k)
{
    if (n - p < k || n - p > 3 * k)
        return;
    if (!k)
    {
        ans++;
        return;
    }
    int x = 0;
    for (int j = p; j < n && j < p + 3; ++j)
    {
        x = x * 10 + s[j] - '0';
        if (x > 255)
            break;
        dfs(j + 1, k - 1);
        if (s[p] == '0')
            break;
    }
}
int main()
{
    int k;
    cin >> k >> s;
    n = s.size();
    dfs(0, k);
    cout << ans;
}
