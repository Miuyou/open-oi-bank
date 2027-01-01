#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s;
    cin >> s;
    int n = s.size(), i = 0;
    while (i < n)
    {
        if (s[i] != '?')
        {
            ++i;
            continue;
        }
        int l = i - 1;
        while (i < n && s[i] == '?')
            ++i;
        int r = i;
        if (l == -1 && r == n)
            break;
        for (int j = l + 1; j < r; ++j)
        {
            if (l == -1)
                s[j] = s[r];
            else if (r == n)
                s[j] = s[l];
            else if (j - l < r - j || s[l] == s[r])
                s[j] = s[l];
            else if (j - l > r - j)
                s[j] = s[r];
        }
    }
    cout << s;
}
