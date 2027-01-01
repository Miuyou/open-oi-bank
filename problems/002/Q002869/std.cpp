#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, p;
    cin >> s >> p;
    int n = s.size(), m = p.size(), ans = 0, cnt = 0;
    for (int i = 0; i + m <= n; ++i)
    {
        int j = 0;
        while (j < m)
        {
            cnt++;
            if (s[i + j] != p[j])
                break;
            j++;
        }
        if (j == m)
            ans++;
    }
    cout << ans << " " << cnt;
}
