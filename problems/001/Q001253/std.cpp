#include <bits/stdc++.h>
using namespace std;
int cnt[26];
int main()
{
    string s;
    cin >> s;
    for (char c : s)
        ++cnt[c - 'a'];
    int odd = 0, ans = 0;
    for (int x : cnt)
        odd += x % 2;
    if (odd > 1)
    {
        cout << -1;
        return 0;
    }
    while (s.size() > 1)
    {
        int n = s.size(), j = n - 1;
        while (s[j] != s[0])
            --j;
        if (j)
        {
            ans += n - 1 - j;
            s.erase(j, 1);
        }
        else
            ans += n / 2;
        s.erase(0, 1);
    }
    cout << ans;
}
