#include <bits/stdc++.h>
using namespace std;
string s;
int n, ans;
long long t;
void dfs(int p, long long sum, long long last)
{
    if (p == n)
    {
        if (sum + last == t)
            ans++;
        return;
    }
    long long x = 0;
    for (int i = p; i < n; ++i)
    {
        x = x * 10 + s[i] - '0';
        if (!p)
            dfs(i + 1, 0, x);
        else
        {
            dfs(i + 1, sum + last, x);
            dfs(i + 1, sum + last, -x);
            dfs(i + 1, sum, last * x);
        }
        if (s[p] == '0')
            break;
    }
}
int main()
{
    cin >> s >> t;
    n = s.size();
    dfs(0, 0, 0);
    cout << ans;
}
