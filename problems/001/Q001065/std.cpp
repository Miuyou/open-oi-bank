#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, u, have[4];
    bool need[4] = {};
    cin >> n >> u;
    for (int i = 0; i < 4; ++i)
        cin >> have[i];
    int cnt = 0, prefix = 0;
    while (n--)
    {
        string s;
        cin >> s;
        if (s == "main")
        {
            ++cnt;
            continue;
        }
        if (s.substr(0, 5) == "std::")
            s = s.substr(5);
        else if (!u)
            ++prefix;
        if (s == "cin" || s == "cout")
            need[0] = true;
        else if (s == "min" || s == "max")
            need[1] = true;
        else if (s == "string")
            need[2] = true;
        else
            need[3] = true;
    }
    int ans = 0;
    for (int i = 0; i < 4; ++i)
        if (need[i] && !have[i])
            ++ans;
    cout << ans << ' ' << prefix << ' ' << abs(cnt - 1);
}
