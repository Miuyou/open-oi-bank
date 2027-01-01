#include <bits/stdc++.h>
using namespace std;
long long s[30];
int n, ans;
void dfs(int i, int k, long long t)
{
    if (!k)
    {
        if (!t)
            ans++;
        return;
    }
    if (n - i < k || s[i + k] - s[i] > t || s[n] - s[n - k] < t)
        return;
    dfs(i + 1, k - 1, t - (s[i + 1] - s[i]));
    dfs(i + 1, k, t);
}
int main()
{
    int k;
    long long t;
    cin >> n >> k >> t;
    for (int i = 1; i <= n; ++i)
        cin >> s[i];
    sort(s + 1, s + n + 1);
    for (int i = 1; i <= n; ++i)
        s[i] += s[i - 1];
    dfs(0, k, t);
    cout << ans;
}
