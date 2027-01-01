#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    int n = s.size(), cnt = 0, len = 0, ans = 0;
    for (int i = 0; i < n; ++i)
    {
        if (s[i] == '#')
        {
            ++cnt;
            ans = max(ans, len);
            len = 0;
        }
        else
        {
            if (s[i] == '!')
            {
                ++i;
                if (i == n || (s[i] != '#' && s[i] != '!'))
                {
                    cout << "INVALID";
                    return 0;
                }
            }
            ++len;
        }
    }
    if (len)
        cout << "INVALID";
    else
        cout << cnt << ' ' << ans;
}
