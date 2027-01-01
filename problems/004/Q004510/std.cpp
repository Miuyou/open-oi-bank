#include <bits/stdc++.h>
using namespace std;
int cur[1 << 19], mask;
string ans;
void dfs(int x)
{
    while (cur[x] < 2)
    {
        int b = cur[x]++;
        dfs((x * 2 + b) & mask);
        ans += '0' + b;
    }
}
int main()
{
    int k;
    cin >> k;
    mask = (1 << (k - 1)) - 1;
    dfs(0);
    reverse(ans.begin(), ans.end());
    cout << ans;
}
