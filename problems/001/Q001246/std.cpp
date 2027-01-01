#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, t;
    cin >> s >> t;
    int n = s.size(), m = t.size(), i = 0, j = 0, ans = 0;
    while (i < n && j < m)
    {
        if (s[i] != t[j])
        {
            cout << -1;
            return 0;
        }
        int x = i, y = j;
        while (x < n && s[x] == s[i])
            ++x;
        while (y < m && t[y] == t[j])
            ++y;
        if (y - j < x - i)
        {
            cout << -1;
            return 0;
        }
        if (y - j > x - i)
            ++ans;
        i = x;
        j = y;
    }
    cout << (i == n && j == m ? ans : -1);
}
