#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, p;
    int k;
    cin >> s >> p >> k;
    int n = s.size(), m = p.size(), cnt = 0, ans = 0;
    for (int i = 0; i + m <= n; ++i)
    {
        int t = 0;
        for (int j = 0; j < m && t <= k; ++j)
            if (p[j] != '?' && s[i + j] != p[j])
                t++;
        if (t <= k)
            cnt++;
        if (t == k)
            ans++;
    }
    cout << cnt << " " << ans;
}
