#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int k, ans = 0;
        cin >> k;
        cin.get();
        string s;
        char ch, c;
        for (int j = 1; j <= k; ++j)
        {
            cin.get(ch);
            s += ch;
        }
        cin.get(c);
        for (char x : s)
        {
            if (x == c)
                ++ans;
        }
        if (i > 1)
            cout << ' ';
        cout << ans;
    }
}
