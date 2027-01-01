#include <bits/stdc++.h>
using namespace std;
string s;
int check(int l, int r, char c)
{
    int ans = 0;
    while (l < r)
    {
        if (s[l] == s[r])
        {
            ++l;
            --r;
        }
        else if (s[l] == c)
        {
            ++ans;
            ++l;
        }
        else if (s[r] == c)
        {
            ++ans;
            --r;
        }
        else
            return INT_MAX;
    }
    return ans;
}
int main()
{
    cin >> s;
    int l = 0, r = (int)s.size() - 1;
    while (l < r && s[l] == s[r])
    {
        ++l;
        --r;
    }
    if (l >= r)
    {
        cout << 0;
        return 0;
    }
    int ans = min(check(l, r, s[l]), check(l, r, s[r]));
    cout << (ans == INT_MAX ? -1 : ans);
}
