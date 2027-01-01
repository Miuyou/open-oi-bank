#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    string s;
    cin >> n >> s;
    bool ok = s[0] == '1';
    int cnt = 1;
    for (int i = 1; i < n; ++i)
    {
        if (s[2 * i - 1] == 'O')
        {
            if (ok)
                break;
            ok = true;
        }
        if (ok)
        {
            ++cnt;
            ok = s[2 * i] == '1';
        }
    }
    cout << ok << ' ' << cnt;
}
