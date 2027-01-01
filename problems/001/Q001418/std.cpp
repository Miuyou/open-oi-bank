#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, cnt = 0, ans = 0;
    string s;
    cin >> n >> s;
    for (int d = 1; 2 * d <= n; ++d)
    {
        bool found = 0;
        int m = 2 * d == n ? n / 2 : n;
        for (int i = 0; i < m; ++i)
            if (s[i] == '.' && s[(i + d) % n] == '.')
            {
                cnt++;
                found = 1;
            }
        if (found)
            ans++;
    }
    cout << cnt << " " << ans;
}
