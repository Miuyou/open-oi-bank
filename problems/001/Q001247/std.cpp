#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    int n = s.size(), ans = 0;
    for (int i = 0; i < n / 2; ++i)
    {
        int j = n - 1 - i;
        if (s[i] != s[j])
        {
            ans++;
            s[i] = s[j] = min(s[i], s[j]);
        }
    }
    cout << ans << "\n"
         << s;
}
