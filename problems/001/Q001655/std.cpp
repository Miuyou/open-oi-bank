#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, c = 0;
    string s, ans;
    cin >> n >> s;
    for (int i = 0; i < n; ++i)
    {
        ans += '0' + c;
        c ^= s[i] - '0';
    }
    if (c)
        cout << -1;
    else
        cout << ans;
}
