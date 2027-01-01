#include <bits/stdc++.h>
using namespace std;
string s;
bool check(int l, int r)
{
    while (l < r)
    {
        if (s[l] != s[r])
            return 0;
        l++;
        r--;
    }
    return 1;
}
int main()
{
    cin >> s;
    int n = s.size(), l = 0, r = n - 1, ans = 0;
    while (l < r && s[l] == s[r])
    {
        l++;
        r--;
    }
    if (l >= r)
    {
        l = (n - 1) / 2;
        r = n / 2;
        while (l && s[l - 1] == s[l])
            l--;
        while (r + 1 < n && s[r + 1] == s[r])
            r++;
        ans = r - l + 1;
    }
    else
    {
        if (check(l + 1, r))
            for (int i = l; i >= 0 && s[i] == s[l]; --i)
                ans++;
        if (check(l, r - 1))
            for (int i = r; i < n && s[i] == s[r]; ++i)
                ans++;
    }
    cout << ans;
}
