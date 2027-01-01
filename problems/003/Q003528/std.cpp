#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, z;
    string s;
    cin >> n >> z >> s;
    for (int i = 0, j = n - 1; i < j; ++i, --j)
    {
        if (s[i] == '?')
            s[i] = s[j];
        if (s[j] == '?')
            s[j] = s[i];
        if (s[i] != s[j])
        {
            cout << -1;
            return 0;
        }
    }
    z -= count(s.begin(), s.end(), '0');
    if (z < 0)
    {
        cout << -1;
        return 0;
    }
    if (n % 2 && s[n / 2] == '?')
    {
        s[n / 2] = z % 2 ? '0' : '1';
        z -= z % 2;
    }
    if (z % 2 || z > count(s.begin(), s.end(), '?'))
    {
        cout << -1;
        return 0;
    }
    for (int i = 0; i < n / 2; ++i)
        if (s[i] == '?')
        {
            s[i] = s[n - i - 1] = z ? '0' : '1';
            if (z)
                z -= 2;
        }
    cout << s;
}
