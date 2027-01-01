#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, t;
    cin >> s >> t;
    int n = s.size(), m = t.size(), l = 0, r = 0;
    while (l < m && s[l] == t[l])
        l++;
    while (r < m && s[n - 1 - r] == t[m - 1 - r])
        r++;
    if (l + r < m)
        cout << "0 0 0";
    else
        cout << l + r - m + 1 << " " << m - r + 1 << " " << l + 1;
}
