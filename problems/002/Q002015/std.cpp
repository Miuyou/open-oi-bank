#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k, m, t;
    string s;
    cin >> n >> k >> m >> t >> s;
    long long r = 0;
    for (char c : s)
        r = (r * 10 + c - '0') % m;
    for (int i = 1; i <= k; ++i)
        r = r * 10 % m;
    string ans = to_string((t - r + m) % m);
    if ((int)ans.size() > k)
        cout << -1;
    else
        cout << string(k - ans.size(), '0') << ans;
}
