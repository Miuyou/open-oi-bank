#include <bits/stdc++.h>
using namespace std;
int c[26];
int main()
{
    string s, ans;
    cin >> s;
    int n = s.size(), last = -1;
    for (char x : s)
        ++c[x - 'a'];
    if (*max_element(c, c + 26) > (n + 1) / 2)
    {
        cout << -1;
        return 0;
    }
    for (int m = n; m; --m)
    {
        int k = -1;
        for (int i = 0; i < 26; ++i)
        {
            if (i == last || !c[i])
                continue;
            if (k < 0 || c[i] > m / 2)
                k = i;
        }
        ans += 'a' + k;
        --c[k];
        last = k;
    }
    cout << ans;
}
